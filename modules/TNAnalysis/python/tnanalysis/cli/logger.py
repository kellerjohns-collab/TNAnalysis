"""Common logging setup."""

from __future__ import annotations

import re
from logging import DEBUG, INFO, Formatter, Logger, LogRecord, getLogger
from logging.handlers import RotatingFileHandler
from typing import TYPE_CHECKING, Any

from rich.logging import RichHandler
from rich.progress import (
    BarColumn,
    Progress,
    TaskProgressColumn,
    TextColumn,
    TimeRemainingColumn,
)

if TYPE_CHECKING:
    from tnanalysis.cli.config import CLIState


def progress_bar(**kwargs: Any) -> Progress:  # noqa: ANN401
    """Return progress bar."""
    return Progress(
        TextColumn("[progress.description]{task.description:>27} "),
        BarColumn(bar_width=None),
        TaskProgressColumn(),
        TimeRemainingColumn(),
        **kwargs,
    )


class FileFormatter(Formatter):
    """File formatter stripping rich console markup."""

    def format(self, record: LogRecord) -> str:
        """Format the log record."""
        if "markup" in record.__dict__ and record.__dict__["markup"] is True:
            original_msg = record.msg
            record.msg = re.sub(r"[\[].*?[\]]", "", original_msg)
            output = super().format(record)
            record.msg = original_msg
            return output
        return super().format(record)


def setup_logger(cli_state: CLIState, name: str | None = None) -> Logger:
    """Prepare logger and write the log file."""
    if not cli_state.log_path.exists():
        cli_state.log_path.mkdir(parents=True)

    if name:
        file_formatter = FileFormatter(
            "%(asctime)s %(levelname)-8s %(message)s",
            datefmt="%Y-%m-%d %H:%M:%S",
        )
        file_path = cli_state.log_path / f"tnanalysis_{name}.log"
        file_handler = RotatingFileHandler(
            file_path,
            mode="a",
            maxBytes=10 * 1024 * 1024,
            backupCount=3,
        )
        file_handler.setFormatter(file_formatter)

    stream_handler = RichHandler(
        show_path=cli_state.debug,
        log_time_format="%Y-%m-%d %H:%M:%S",
    )

    logger = getLogger()
    if name:
        logger.addHandler(file_handler)
    logger.addHandler(stream_handler)
    if cli_state.debug:
        logger.setLevel(DEBUG)
    else:
        logger.setLevel(INFO)

    logger.info("[blue]TNAnalysis[/blue]", extra={"markup": True})

    return logger


__all__ = ["Logger", "setup_logger"]
