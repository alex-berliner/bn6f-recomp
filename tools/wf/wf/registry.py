"""Every workflow, by name: what `wf status`, `wf answer` and `wf docs` go through."""
from collections.abc import Callable
from dataclasses import dataclass
from types import ModuleType

from wf.burr_typed import GraphView
from wf.graphs import capture, discover, facts, intervene, record, verify


@dataclass(frozen=True)
class WorkflowEntry:
    name: str
    project: str           # the Burr UI project its runs are tracked under
    graph: Callable[[], GraphView]
    module: ModuleType     # its docstring says what the workflow is for


WORKFLOWS: tuple[WorkflowEntry, ...] = (
    WorkflowEntry("verify", verify.PROJECT, verify.verify_graph, verify),
    WorkflowEntry("capture", capture.PROJECT, capture.capture_graph, capture),
    WorkflowEntry("intervene", intervene.PROJECT, intervene.intervene_graph, intervene),
    WorkflowEntry("intervene-pilot", intervene.PROJECT_PILOT, intervene.intervene_pilot_graph, intervene),
    WorkflowEntry("facts", facts.PROJECT, facts.facts_graph, facts),
    WorkflowEntry("record", record.PROJECT, record.record_graph, record),
    WorkflowEntry("discover", discover.PROJECT, discover.discover_graph, discover),
)


def workflow_named(name: str) -> WorkflowEntry:
    for entry in WORKFLOWS:
        if entry.name == name:
            return entry
    raise ValueError(f"no workflow named {name!r}; there are {', '.join(entry.name for entry in WORKFLOWS)}")
