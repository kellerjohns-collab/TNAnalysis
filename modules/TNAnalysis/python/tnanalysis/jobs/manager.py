"""Job manager."""

from __future__ import annotations

import json
from importlib import import_module
from typing import TYPE_CHECKING, Any

import magic

from tnanalysis.cli.config import cli_state
from tnanalysis.native_enums import NativeEnum

if TYPE_CHECKING:
    from pathlib import Path

    from TNAnalysis.config import GlobalConfigBase, JobConfigBase


class JobManager:
    """Job manager."""

    def __init__(self, job_name: str, analysis_name: str = "") -> None:
        """Initialize the job."""
        if not analysis_name:
            analysis_name = cli_state.analysis_name

        self.job_name: str = job_name
        self.scale: float = 1.0

        # config
        self.global_config = import_module(
            f"{analysis_name}.analysis",
        ).GlobalConfig
        self.job_config = import_module(
            f"{analysis_name}.{self.job_name}",
        ).JobConfig

        # paths
        self.output_path = cli_state.analysis_path / job_name
        if not self.output_path.exists():
            self.output_path.mkdir(parents=True)

        self._histograms_path = self.output_path / "hist"
        self._latex_path = self.output_path / "latex"
        self._plots_path = self.output_path / "plots"

        self._config_file = self.output_path / "config.json"

    def config_file(self, validate: bool = True) -> Path:
        """Return the configuration file path."""
        if validate and not self._config_file.exists():
            error = f"Configuration file {self._config_file} does not exist."
            raise FileNotFoundError(error)
        return self._config_file

    def histograms_path(self, validate: bool = True) -> Path:
        """Return the histograms path."""
        if validate and not self._histograms_path.exists():
            error = f"Histograms path {self._histograms_path} does not exist."
            raise FileNotFoundError(error)
        return self._histograms_path

    def latex_path(self, validate: bool = True) -> Path:
        """Return the LaTeX path."""
        if validate and not self._latex_path.exists():
            error = f"LaTeX path {self._latex_path} does not exist."
            raise FileNotFoundError(error)
        return self._latex_path

    def plots_path(self, validate: bool = True) -> Path:
        """Return the plots path."""
        if validate and not self._plots_path.exists():
            error = f"Plots path {self._plots_path} does not exist."
            raise FileNotFoundError(error)
        return self._plots_path

    def representative_metadata_file(self) -> str:
        """Return the representative metadata file path or URL."""
        if not cli_state.representative_metadata.exists():
            error = (
                f"Representative metadata file '{cli_state.representative_metadata}' "
                "does not exist."
            )
            raise FileNotFoundError(error)

        if cli_state.direct_io and magic.from_file(
            cli_state.representative_metadata,
        ).startswith("ASCII"):
            with cli_state.representative_metadata.open("r") as f:
                return f.read().strip()
        return str(cli_state.representative_metadata)

    def samples_set(self) -> set[str]:
        """Return the set of job input samples."""
        samples: set[str] = set()
        # TODO: data is not always there
        samples.add("data")
        samples.update({sample.id for sample in self.job_config.samples})
        samples.update({sample.id for sample in self.job_config.signals})
        return samples

    @staticmethod
    def _config_to_dictionary(
        configuration: GlobalConfigBase | JobConfigBase,
    ) -> dict[str, Any]:
        dictionary = {}
        for attribute in dir(configuration):
            if not attribute.startswith("_"):
                dictionary[attribute] = getattr(configuration, attribute)
                if isinstance(dictionary[attribute], NativeEnum):
                    dictionary[attribute] = dictionary[attribute].native_value
        return dictionary

    def generate_config(self) -> None:
        """Generate the job configuration."""
        config: dict[str, str | dict[str, Any]] = {
            "id": self.job_name,
            "global": self._config_to_dictionary(self.global_config),
            "job": self._config_to_dictionary(self.job_config),
        }

        if not isinstance(config["global"], dict) or not isinstance(
            config["job"],
            dict,
        ):
            error = "GlobalConfig and JobConfig must be dictionaries."
            raise TypeError(error)

        config["global"]["truthMode"] = cli_state.truth_mode
        config["job"]["truthMode"] = cli_state.truth_mode

        events_per_job = int(self.global_config.eventsPerJob / self.scale)
        config["global"]["eventsPerJob"] = events_per_job
        if self.job_config.eventsPerJob > 0:
            events_per_job = int(self.job_config.eventsPerJob / self.scale)
            config["job"]["eventsPerJob"] = events_per_job

        with self._config_file.open("w") as output:
            json.dump(
                config,
                output,
                default=lambda o: o.__dict__,
                sort_keys=True,
                indent=4,
            )
