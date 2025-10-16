"""CLI completions for TNAnalysis."""

# Note: Future annotations are not supported by typer yet.

from collections.abc import Generator

import typer

from tnanalysis.jobs.helpers import list_all_analyses, list_all_jobs
from tnanalysis.samples.management import list_all_samples


def autocomplete_analysis(incomplete: str) -> Generator[str, None, None]:
    """Autocomplete analysis names."""
    for analysis_name in list_all_analyses():
        if analysis_name.startswith(incomplete):
            yield analysis_name


def autocomplete_truth_mode() -> list[tuple[str, str]]:
    """Autocomplete truth mode."""
    return [
        ("0", "Only truth-matched leptons are considered."),
        ("1", "All leptons are considered."),
        (
            "2",
            (
                "Fake composition mode - only non-prompt "
                "and misidentified leptons are considered."
            ),
        ),
    ]


def autocomplete_job(ctx: typer.Context, incomplete: str) -> Generator[str, None, None]:
    """Autocomplete job names."""
    if not ctx.parent:
        return

    analysis_name = ctx.parent.params.get("analysis_name")
    if not analysis_name:
        return

    existing_names = ctx.params.get("job") or []

    for job_name in list_all_jobs(analysis_name):
        if job_name.startswith(incomplete) and job_name not in existing_names:
            yield job_name


def autocomplete_inputs(
    ctx: typer.Context,
    incomplete: str,
) -> Generator[str, None, None]:
    """Autocomplete input samples.

    Note: Currently all available samples will be taken into account as there
    is no way to filter by job.
    """
    if not ctx.parent:
        return

    analysis_name = ctx.parent.params.get("analysis_name")
    if not analysis_name:
        return

    all_samples = list_all_samples(analysis_name)
    for sample in all_samples:
        if sample.startswith(incomplete):
            yield sample
