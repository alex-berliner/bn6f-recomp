"""Every test tracks its runs in a temporary directory and keeps its own locks (and install
freeze): nothing reads or writes the real state."""
from pathlib import Path

import pytest

from wf.tools import locks


@pytest.fixture(autouse=True)
def private_tracking_dir(monkeypatch: pytest.MonkeyPatch, tmp_path: Path) -> None:
    """Test runs are tracked in a temporary directory, never in the Burr UI's ~/.burr."""
    monkeypatch.setenv("WF_BURR_DIR", str(tmp_path / "burr"))


@pytest.fixture(autouse=True)
def private_state_dir(monkeypatch: pytest.MonkeyPatch, tmp_path: Path) -> None:
    """Locks and the install freeze live in a temporary directory, never in build-wf-state."""
    monkeypatch.setattr(locks, "STATE_DIR", tmp_path / "state")
    monkeypatch.setattr(locks, "FREEZE", tmp_path / "state" / "install-freeze")
