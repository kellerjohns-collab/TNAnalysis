"""Task executor."""

from __future__ import annotations

from concurrent.futures import ProcessPoolExecutor
from dataclasses import dataclass
from subprocess import PIPE, Popen, run
from typing import IO, TYPE_CHECKING

from tnanalysis.cli.logger import progress_bar

if TYPE_CHECKING:
    from tnanalysis.cli.logger import Logger


@dataclass
class TaskResult:
    """Task result class."""

    returncode: int
    stdout: str | None = None
    stderr: str | None = None


class TaskExecutor:
    """Task executor class."""

    def __init__(
        self,
        executable: str,
        arguments: list[str],
        logger: Logger | None = None,
    ) -> None:
        """Initialize task executor."""
        self.executable: str = executable
        self.arguments: list[str] = arguments
        self.logger: Logger | None = logger

    def dry_run(self) -> None:
        """Dry run the task."""
        if self.logger:
            self.logger.info(
                "Would execute command: %s",
                " ".join([self.executable, *self.arguments]),
            )

    def execute(self) -> TaskResult:
        """Execute the task."""
        if self.logger is not None:
            process = Popen(
                [self.executable, *self.arguments],
                stdout=PIPE,
                stderr=PIPE,
            )
            while (returncode := process.poll()) is None:
                if process.stdout and process.stderr:
                    self.log_output(process.stdout, process.stderr)
            return TaskResult(returncode)

        process_run = run(
            [self.executable, *self.arguments],
            capture_output=True,
            check=False,
        )
        return TaskResult(
            process_run.returncode,
            process_run.stdout.decode("utf-8").strip(),
            process_run.stderr.decode("utf-8").strip(),
        )

    def log_output(self, stdout: IO[bytes], stderr: IO[bytes]) -> None:
        """Log the output of the task."""
        if self.logger is None:
            return

        for line in iter(stdout.readline, b""):
            self.logger.info(line.decode("utf-8").strip())
        for line in iter(stderr.readline, b""):
            self.logger.error(line.decode("utf-8").strip())


class ParallelTaskManager:
    """Parallel task manager class."""

    def __init__(self, workers: int, tasks: list[TaskExecutor]) -> None:
        """Initialize parallel task manager."""
        self.workers: int = workers
        self.tasks: list[TaskExecutor] = tasks

    @staticmethod
    def execute_task(task: TaskExecutor) -> TaskResult:
        """Execute a task."""
        return task.execute()

    def run(self) -> list[TaskResult]:
        """Run the tasks in parallel."""
        with (
            ProcessPoolExecutor(max_workers=self.workers) as executor,
            progress_bar(transient=True) as progress,
        ):
            progress_task = progress.add_task("Running", total=len(self.tasks))
            futures = [executor.submit(self.execute_task, task) for task in self.tasks]

            while (n_finished := sum([future.done() for future in futures])) < len(
                futures,
            ):
                progress.update(progress_task, completed=n_finished)

            return [future.result() for future in futures]
