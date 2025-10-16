"""Configuration utilities."""

from __future__ import annotations

from os import environ
from pathlib import Path
from typing import Any


class CLIState:
    """Execution configuration state."""

    def __init__(self) -> None:
        """Initialize configuration state."""
        self._locked: bool = False
        self.debug: bool = False

        self.installation_path: Path = Path(environ["TNANALYSIS"])
        self.output_path: Path
        self.ntuples_path: Path
        self.log_path: Path

        self.truth_mode: int

        self.analysis_name: str = ""
        self.analysis_path: Path

        self.representative_metadata: Path = Path(
            environ["ANALYSIS_SYSTEMATICS_METADATA"],
        )
        self.direct_io: bool = environ.get("ANALYSIS_DIRECT_IO", "0") == "1"
        self.direct_io_rucio: bool = environ.get("ANALYSIS_DIRECT_IO_RUCIO", "0") == "1"

    def __setattr__(self, name: str, value: Any) -> None:  # noqa: ANN401
        """Set an attribute."""
        if hasattr(self, "_locked") and self._locked:
            error = "Cannot modify locked CLIState."
            raise AttributeError(error)
        super().__setattr__(name, value)

    def lock(self) -> None:
        """Lock the configuration state."""
        self._locked = True

    def set_paths(
        self: CLIState,
        output_path: Path,
        ntuples_path: Path,
    ) -> None:
        """Set the output and ntuples paths."""
        self.output_path = output_path
        self.ntuples_path = ntuples_path
        self.log_path = self.output_path / "logs"

    def set_analysis_name(self, name: str) -> None:
        """Set the analysis name."""
        self.analysis_name = name
        # TODO: enum?
        if self.truth_mode == 2:  # noqa: PLR2004
            self.analysis_path = self.output_path / f"{self.analysis_name}_composition"
        else:
            self.analysis_path = self.output_path / self.analysis_name


# Global state
cli_state = CLIState()
