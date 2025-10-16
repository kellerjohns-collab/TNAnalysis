"""TNAnalysis CLI."""

# Note: Future annotations are not supported by typer yet.

from pathlib import Path
from sys import argv
from typing import Annotated

import typer

from tnanalysis import __version__
from tnanalysis.cli.completions import autocomplete_analysis, autocomplete_truth_mode
from tnanalysis.cli.config import cli_state
from tnanalysis.samples.preparation import app as samples_app
from tnanalysis.tasks.plot import app as plot_app

application = typer.Typer()
application.add_typer(plot_app)
application.add_typer(samples_app)


def version_callback(value: bool) -> None:
    """Version callback."""
    if value:
        typer.echo(f"TNAnalysis, version {__version__}")
        raise typer.Exit


@application.callback()
def main(
    analysis_name: Annotated[
        str,
        typer.Option(
            "--analysis",
            help="Name of the analysis.",
            show_default=False,
            autocompletion=autocomplete_analysis,
            envvar="ANALYSIS_NAME",
        ),
    ],
    output_path: Annotated[
        Path,
        typer.Option(
            "--output-path",
            help="Path to the output.",
            show_default=False,
            envvar="ANALYSIS_OUTPUT_DIR",
        ),
    ],
    ntuples_path: Annotated[
        Path,
        typer.Option(
            "--ntuples-path",
            help="Path to the ntuples.",
            show_default=False,
            envvar="ANALYSIS_NTUPLES_DIR",
        ),
    ],
    truth_mode: Annotated[
        int,
        typer.Option(
            "--truth-mode",
            help="Analysis truth mode.",
            autocompletion=autocomplete_truth_mode,
            envvar="ANALYSIS_TRUTH_MODE",
        ),
    ] = 0,
    verbose: Annotated[
        bool,
        typer.Option(
            "--verbose",
            help="Enable verbose output.",
            envvar="ANALYSIS_VERBOSE",
        ),
    ] = False,
    version: Annotated[  # noqa: ARG001
        bool,
        typer.Option(
            "--version",
            help="Show version and exit.",
            callback=version_callback,
            is_eager=True,
        ),
    ] = False,
) -> None:
    """TNAnalysis CLI app."""
    if "--help" in argv:
        return

    cli_state.debug = verbose
    cli_state.truth_mode = truth_mode
    cli_state.set_paths(output_path, ntuples_path)
    cli_state.set_analysis_name(analysis_name)

    cli_state.lock()
