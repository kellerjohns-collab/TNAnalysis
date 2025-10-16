"""Collection of scripts to prepare the input samples for TNAnalysis."""

from __future__ import annotations

from multiprocessing import cpu_count
from pathlib import Path  # noqa: TC003
from typing import Annotated

import typer
import yaml

from tnanalysis.cli.completions import autocomplete_inputs, autocomplete_job
from tnanalysis.cli.config import cli_state
from tnanalysis.cli.logger import Logger, setup_logger
from tnanalysis.jobs.manager import JobManager
from tnanalysis.samples.management import (
    FileInfo,
    load_metadata_info,
    write_files_to_csv,
)
from tnanalysis.tasks.executor import ParallelTaskManager, TaskExecutor

app = typer.Typer()


def query_file_event_count(logger: Logger, sample_files: list[FileInfo]) -> None:
    """Query the number of events in files."""
    tasks = [
        TaskExecutor(
            "tn_jobs",
            [file_info.local_path if file_info.local_path else file_info.remote_url],
        )
        for file_info in sample_files
    ]

    num_cores = cpu_count()
    task_manager = ParallelTaskManager(num_cores, tasks)
    logger.info("Querying file event count using %d parallel processes...", num_cores)
    results = task_manager.run()
    logger.info("File event count query finished.")

    for file_info, result in zip(sample_files, results, strict=True):
        if result.returncode != 0:
            logger.error("Error in file event count query: %s", result.stderr)
        else:
            file_info.events = int(result.stdout) if result.stdout else 0
            logger.info(
                'Event count for file "%s" is %d',
                file_info.label,
                file_info.events,
            )


def query_metadata_files(
    logger: Logger,
    sample_files: list[FileInfo],
    metadata_files_dict: dict[str, FileInfo],
) -> None:
    """Query metadata files for sample files."""
    for file_info in sample_files:
        for metadata_label in metadata_files_dict:
            if file_info.label.split(".")[0] == metadata_label:
                file_info.metadata_label = metadata_label
                logger.info(
                    'Metadata for file "%s" is "%s"',
                    file_info.label,
                    file_info.metadata_label,
                )
                break
        if not file_info.metadata_label:
            error = f'No metadata found for file "{file_info.label}"'
            logger.error(error)
            raise RuntimeError(error)


@app.command()
def setup_datasets(
    job: Annotated[
        str,
        typer.Argument(
            help="A job to process.",
            show_default=False,
            autocompletion=autocomplete_job,
        ),
    ],
    rse: Annotated[str, typer.Argument(help="RSE to use.", show_default=False)],
    dataset_list: Annotated[
        Path,
        typer.Argument(help="Dataset list file path.", show_default=False),
    ],
    input_sample: Annotated[
        str,
        typer.Option(
            "-i",
            "--input",
            help="Input samples.",
            show_default=False,
            autocompletion=autocomplete_inputs,
        ),
    ] = "all",
) -> None:
    """Prepare datasets for processing."""
    logger = setup_logger(cli_state, "setup_datasets")

    # try if rucio is available
    try:
        from tnanalysis.samples.rucio import init_rucio

        init_rucio()
    except ImportError:
        error = "Rucio is not available. Please enable it first."
        logger.error(error)  # noqa: TRY400
        raise typer.Exit(10) from None

    logger.info("Preparing datasets...")

    job_manager = JobManager(job)
    if input_sample != "all":
        # TODO: special cases
        samples = [input_sample]
    else:
        samples = sorted(job_manager.samples_set())

    with dataset_list.open("r") as f:
        dataset_data = yaml.safe_load(f)

    from tnanalysis.samples.rucio import query_files_for_datasets

    # process metadata
    metadata_csv_path = cli_state.ntuples_path / "metadata.csv"
    if not metadata_csv_path.exists():
        logger.info("Processing metadata...")
        metadata_files = query_files_for_datasets(
            logger,
            "metadata",
            [dataset_data["metadata"]],
            rse,
            cli_state.ntuples_path,
        )
        metadata_labels_set = set()
        for file in metadata_files:
            if file.label in metadata_labels_set:
                error = f"Duplicate metadata label found: {file.label}"
                raise ValueError(error)
            metadata_labels_set.add(file.label)
        write_files_to_csv(metadata_csv_path, metadata_files)
        metadata_files_dict = {file.label: file for file in metadata_files}
    else:
        logger.info("Metadata CSV file already exists, skipping...")
        metadata_files_dict = load_metadata_info()

    if not metadata_files_dict:
        error = "No metadata files found. Please check the metadata dataset."
        raise RuntimeError(error)

    # process sample datasets
    for sample_id, datasets in dataset_data["samples"].items():
        if sample_id not in samples:
            continue

        logger.info('Processing sample: "%s"', sample_id)
        dataset_csv_path = cli_state.ntuples_path / f"{sample_id}.csv"
        if dataset_csv_path.exists():
            logger.info("Sample CSV file already exists, skipping...")
            continue

        sample_files = query_files_for_datasets(
            logger,
            sample_id,
            datasets,
            rse,
            cli_state.ntuples_path,
        )
        query_file_event_count(logger, sample_files)
        query_metadata_files(logger, sample_files, metadata_files_dict)
        write_files_to_csv(dataset_csv_path, sample_files)
