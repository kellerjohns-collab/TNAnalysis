"""Samples management classes and functions."""

from __future__ import annotations

from csv import reader, writer
from dataclasses import dataclass
from typing import TYPE_CHECKING

from tnanalysis.cli.config import cli_state
from tnanalysis.enums import Campaign
from tnanalysis.jobs.helpers import list_all_jobs
from tnanalysis.jobs.manager import JobManager

if TYPE_CHECKING:
    from pathlib import Path


@dataclass
class FileInfo:
    """File information."""

    label: str
    campaign: Campaign
    fast_sim: bool
    events: int = -1
    metadata_label: str = ""

    remote_url: str = ""
    rucio_url: str = ""
    local_path: str = ""

    def __repr__(self) -> str:
        """Return a string representation of the object."""
        return (
            f"FileInfo(label={self.label}, campaign={self.campaign}, "
            f"fast_sim={self.fast_sim}, events={self.events})"
        )

    @staticmethod
    def csv_header() -> list[str]:
        """Return the CSV header."""
        return [
            "label",
            "campaign",
            "fast_sim",
            "events",
            "metadata",
            "remote_url",
            "rucio_url",
            "local_path",
        ]

    def to_csv(self) -> list[str | int]:
        """Return a CSV row."""
        return [
            self.label,
            self.campaign.value,
            1 if self.fast_sim else 0,
            self.events,
            self.metadata_label,
            self.remote_url,
            self.rucio_url,
            self.local_path,
        ]

    @classmethod
    def from_csv(cls, row: list[str]) -> FileInfo:
        """Parse a CSV row."""
        if len(row) != len(cls.csv_header()):
            error = "Invalid CSV row length"
            raise ValueError(error)

        instance = cls(
            label=row[0],
            campaign=Campaign(row[1]),
            fast_sim=int(row[2]) == 1,
        )
        instance.events = int(row[3])
        instance.metadata_label = row[4]
        instance.remote_url = row[5]
        instance.rucio_url = row[6]
        instance.local_path = row[7]
        return instance


def list_all_samples(analysis_name: str) -> list[str]:
    """List all samples for a given analysis."""
    all_jobs = list_all_jobs(analysis_name)
    job_managers = [JobManager(job_name, analysis_name) for job_name in all_jobs]
    all_samples = set()
    all_samples.add("data")
    for job_manager in job_managers:
        all_samples.update(job_manager.samples_set())
    return sorted(all_samples)


def load_metadata_info() -> dict[str, FileInfo]:
    """Load metadata information."""
    metadata_csv_path = cli_state.ntuples_path / "metadata.csv"
    if not metadata_csv_path.exists():
        error = f"Metadata CSV file does not exist: {metadata_csv_path}"
        raise RuntimeError(error)

    metadata_files = read_files_from_csv(metadata_csv_path)
    if not metadata_files:
        error = "No metadata files found. Please check the metadata setup."
        raise RuntimeError(error)

    return {file.label: file for file in metadata_files}


def load_sample_info(sample_id: str) -> list[FileInfo]:
    """Load sample information."""
    dataset_csv_path = cli_state.ntuples_path / f"{sample_id}.csv"
    if not dataset_csv_path.exists():
        error = f"Sample CSV file does not exist: {dataset_csv_path}"
        raise RuntimeError(error)

    sample_files = read_files_from_csv(dataset_csv_path)
    if not sample_files:
        error = "No sample files found. Please check the setup."
        raise RuntimeError(error)

    return sample_files


def read_files_from_csv(csv_path: Path) -> list[FileInfo]:
    """Read files from CSV."""
    with csv_path.open("r", newline="") as f:
        csv_reader = reader(f, dialect="excel")
        next(csv_reader)  # skip header
        return [FileInfo.from_csv(row) for row in csv_reader]


def write_files_to_csv(csv_path: Path, file_info_list: list[FileInfo]) -> None:
    """Write files to CSV."""
    with csv_path.open("w", newline="") as f:
        csv_writer = writer(f, dialect="excel")
        csv_writer.writerow(FileInfo.csv_header())
        for file in file_info_list:
            csv_writer.writerow(file.to_csv())
