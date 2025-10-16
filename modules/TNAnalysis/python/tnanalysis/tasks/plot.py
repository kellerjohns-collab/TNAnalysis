"""Plotting related tasks."""

from __future__ import annotations

from typing import TYPE_CHECKING, Annotated

import typer

from tnanalysis.cli.completions import autocomplete_job
from tnanalysis.cli.config import cli_state
from tnanalysis.cli.logger import setup_logger
from tnanalysis.native_enums import SystematicsType
from tnanalysis.tasks.executor import TaskExecutor
from tnanalysis.tasks.runner import TaskRunner

if TYPE_CHECKING:
    from tnanalysis.cli.logger import Logger
    from tnanalysis.jobs.manager import JobManager

app = typer.Typer()


@app.command()
def plot(
    job: Annotated[
        list[str],
        typer.Argument(
            ...,
            help="List of jobs to process.",
            show_default=False,
            autocompletion=autocomplete_job,
        ),
    ],
    truth: Annotated[
        bool,
        typer.Option(
            "--truth",
            help="Truth tree inputs.",
            show_default=False,
        ),
    ] = False,
    systematics: Annotated[
        SystematicsType,
        typer.Option(
            "-s",
            "--systematics",
            help="Systematics set to plot.",
        ),
    ] = SystematicsType.Nominal.value,
    mode: Annotated[
        str,
        typer.Option(
            "-m",
            "--mode",
            help="Special plot mode.",
            show_default=False,
        ),
    ] = "Nominal",
    overlay: Annotated[
        bool,
        typer.Option(
            "-o",
            "--overlay",
            help="Overlay signal histograms.",
            show_default=False,
        ),
    ] = False,
    fit: Annotated[
        bool,
        typer.Option(
            "-f",
            "--fit",
            help="Enable simple fit.",
            show_default=False,
        ),
    ] = False,
    scale: Annotated[
        bool,
        typer.Option(
            "--scale",
            help="Enable histogram scaling.",
            show_default=False,
        ),
    ] = False,
    significance: Annotated[
        bool,
        typer.Option(
            "--significance",
            help="Enable signal significance calculation.",
            show_default=False,
        ),
    ] = False,
    no_pub: Annotated[
        bool,
        typer.Option(
            "--no-pub",
            help="Disable publication labels.",
            show_default=False,
        ),
    ] = False,
    archive: Annotated[
        bool,
        typer.Option(
            "-a",
            "--archive",
            help="Archive the output.",
            show_default=False,
        ),
    ] = False,
) -> None:
    """Plot histograms."""
    logger = setup_logger(cli_state, "plot")
    task = PlotTask(
        logger,
        job,
        truth,
        systematics,
        mode,
        overlay,
        fit,
        scale,
        significance,
        no_pub,
        archive,
    )
    task.execute()


class PlotTask(TaskRunner):
    """Main plotting task."""

    def __init__(
        self,
        logger: Logger,
        job: list[str],
        truth: bool,
        systematics: SystematicsType,
        mode: str,
        overlay: bool,
        fit: bool,
        scale: bool,
        significance: bool,
        no_pub: bool,
        archive: bool,
    ) -> None:
        """Initialize the plotting task."""
        super().__init__(logger, job)
        self.truth = truth
        self.systematics = systematics
        self.mode = mode
        self.overlay = overlay
        self.fit = fit
        self.scale = scale
        self.significance = significance
        self.no_pub = no_pub
        self.archive = archive

    @property
    def task_description(self) -> str:
        """Task description."""
        return "Plotting"

    def run_job(self, job: JobManager) -> int:
        """Run the plotting task."""
        job.generate_config()

        extra_args: list[str] = [
            "--systematics",
            self.systematics.value,
            "--mode",
            self.mode,
        ]
        if self.truth:
            extra_args.append("--truth")
            extra_args.append("--no-fakes")
        # TODO: disable fakes
        if self.overlay:
            extra_args.append("-o")
        if self.fit:
            extra_args.append("-f")
        if self.scale:
            extra_args.append("--scale")
        if self.significance:
            extra_args.append("--significance")
        if self.no_pub:
            extra_args.append("--no-pub")
        if self.archive:
            extra_args.append("--archive")
        # TODO: fit inputs with fit mode

        executor = TaskExecutor(
            "tn_plot",
            [
                str(job.config_file()),
                job.representative_metadata_file(),
                str(job.histograms_path()),
                str(job.output_path),
                str(job.plots_path()),
                str(job.latex_path()),
                *extra_args,
            ],
            logger=self.logger,
        )
        return executor.execute().returncode
