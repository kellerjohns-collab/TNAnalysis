"""Task runner."""

from __future__ import annotations

from abc import ABC, abstractmethod
from typing import TYPE_CHECKING

from rich import print as rprint

from tnanalysis.cli.config import cli_state
from tnanalysis.jobs.manager import JobManager

if TYPE_CHECKING:
    from tnanalysis.cli.logger import Logger


class TaskRunner(ABC):
    """Main task runner abstract base class."""

    def __init__(self, logger: Logger, job_list: list[str]) -> None:
        """Initialize task runner."""
        self.logger = logger
        self.jobs = [JobManager(job) for job in job_list]

    @property
    @abstractmethod
    def task_description(self) -> str:
        """Task description."""

    @abstractmethod
    def run_job(self, job: JobManager) -> int:
        """Run a specific job."""

    def execute(self) -> None:
        """Execute the task."""
        self.logger.info(
            '%s for analysis "%s"',
            self.task_description,
            cli_state.analysis_name,
        )

        failed = []
        for job in self.jobs:
            rprint()
            self.logger.info('Running for job configuration "%s"', job.job_name)
            status = self.run_job(job)
            if status != 0:
                self.logger.error(
                    'Error running configuration "%s", code %d',
                    job.job_name,
                    status,
                )
                failed.append(job.job_name)

        if failed:
            rprint()
            self.logger.error(
                "[bold red]Failed[/bold red]: %s",
                " ".join(failed),
                extra={"markup": True},
            )
        else:
            rprint()
            self.logger.info(
                "[green]All jobs done successfully[/green]",
                extra={"markup": True},
            )
