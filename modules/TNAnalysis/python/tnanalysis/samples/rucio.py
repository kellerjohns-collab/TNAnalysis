"""Rucio helpers for dataset discovery."""

from __future__ import annotations

from typing import TYPE_CHECKING

import typer

from rucio.client.didclient import DIDClient
from rucio.client.replicaclient import ReplicaClient
from tnanalysis.cli.logger import progress_bar
from tnanalysis.enums import Campaign
from tnanalysis.samples.management import FileInfo

if TYPE_CHECKING:
    from pathlib import Path

    from tnanalysis.cli.logger import Logger


def init_rucio() -> tuple[DIDClient, ReplicaClient]:
    """Initialize rucio."""
    return DIDClient(), ReplicaClient()


def file_info_from_string(file_string: str) -> tuple[bool, Campaign, bool]:
    """Parse a file info string."""
    valid = True
    try:
        if "data" in file_string.lower():
            campaign = Campaign.from_year(int(file_string.split("_")[-1]))
        else:
            campaign = Campaign(file_string.split("_")[-1])
    except ValueError:
        campaign = Campaign.MC20a
        valid = False
    fast_sim = "_fast" in file_string
    return valid, campaign, fast_sim


def find_local_file(local_path: Path, dataset: str, file: dict[str, str]) -> str:
    """Find a local file for the remote one."""
    if not local_path:
        return ""

    local_dataset = local_path / dataset
    if not local_dataset.exists():
        return ""

    local_file = local_dataset / file["name"]
    if not local_file.exists():
        error = f'Local file "{local_file}" does not exist'
        raise RuntimeError(error)

    return str(local_file)


def query_files_for_datasets(
    logger: Logger,
    sample_id: str,
    dataset_list: list[str],
    rse: str,
    local_path: Path,
) -> list[FileInfo]:
    """Query files for a dataset via rucio."""
    rucio_did_client, rucio_replica_client = init_rucio()

    files = []

    for dataset in dataset_list:
        logger.info('Processing dataset "%s"', dataset)
        current_index = 0
        scope = ".".join(
            dataset.split(".")[:2] if ":" not in dataset else dataset.split(":")[0],
        )

        dataset_files = rucio_did_client.list_files(scope, dataset)
        dataset_files = sorted(dataset_files, key=lambda d: d["name"])
        with progress_bar(transient=True) as progress:
            task = progress.add_task("Processing dataset", total=len(dataset_files))
            for file in dataset_files:
                current_index += 1
                replicas = rucio_replica_client.list_replicas(
                    [{"scope": scope, "name": file["name"]}],
                    rse_expression=rse,
                    domain="lan",
                )
                has_replica = False
                for replica in replicas:
                    for pfns in replica["pfns"]:
                        has_replica = True

                        if sample_id == "metadata":
                            file_label = pfns.split(".")[-3]
                            valid, campaign, fast_sim = file_info_from_string(
                                file_label,
                            )
                        else:
                            file_label = f"{dataset.split('.')[-2]}.{current_index}"
                            valid, campaign, fast_sim = file_info_from_string(
                                dataset.split(".")[-2],
                            )

                        if not valid:
                            logger.info('Skipping file "%s"', file_label)
                            continue

                        logger.info('File "%s" with replica "%s"', file_label, pfns)

                        file_info = FileInfo(file_label, campaign, fast_sim)
                        file_info.remote_url = pfns
                        file_info.rucio_url = f"rucio://rucio-lb-prod.cern.ch/replicas/{file['scope']}/{file['name']}"
                        file_info.local_path = find_local_file(
                            local_path,
                            dataset,
                            file,
                        )

                        files.append(file_info)
                        break

                if not has_replica:
                    logger.error(
                        'No replica found for file "%s" in dataset "%s"',
                        file["name"],
                        dataset,
                    )
                    raise typer.Exit(20)

                progress.update(task, advance=1)

    return files
