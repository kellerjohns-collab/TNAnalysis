"""Common enums."""

from __future__ import annotations

from enum import Enum


class Campaign(Enum):
    """Campaign enum."""

    MC20a = "MC20a"
    MC20d = "MC20d"
    MC20e = "MC20e"

    @classmethod
    def from_year(cls, year: int) -> Campaign:
        """Get campaign from year."""
        if year in {15, 16}:
            return cls.MC20a
        if year == 17:  # noqa: PLR2004
            return cls.MC20d
        if year == 18:  # noqa: PLR2004
            return cls.MC20e

        error = f"Unknown year: {year}"
        raise ValueError(error)
