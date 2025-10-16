"""Job helper functions."""

from __future__ import annotations

import importlib
import inspect
import pkgutil

from TNAnalysis.config import JobConfigBase

from tnanalysis.cli.config import cli_state


def list_all_analyses() -> list[str]:
    """List all available analyses."""
    python_path = cli_state.installation_path / "python"
    return [
        path.name
        for path in python_path.iterdir()
        if path.is_dir() and path.name != "TNAnalysis"
    ]


def list_all_jobs(analysis_name: str) -> list[str]:
    """List all jobs for the analysis."""
    analysis_package = importlib.import_module(analysis_name)
    analysis_jobs = pkgutil.iter_modules(analysis_package.__path__)

    all_jobs: list[str] = []
    for _, job_name, is_pkg in analysis_jobs:
        if is_pkg:
            continue
        job_candidate = importlib.import_module(f"{analysis_name}.{job_name}")
        all_jobs.extend(
            job_name
            for c in inspect.getmembers(job_candidate, inspect.isclass)
            if issubclass(c[1], JobConfigBase) and c[0] == "JobConfig"
        )
    return all_jobs
