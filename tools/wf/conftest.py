"""Present so pytest puts tools/wf on sys.path (rootdir conftest, prepend import mode): then
`python3 -m pytest tools/wf/tests` finds `wf` from the repo root, not only with PYTHONPATH=. in tools/wf."""
