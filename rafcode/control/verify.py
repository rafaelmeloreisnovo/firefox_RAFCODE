from pathlib import Path
import hashlib
import json
import sys

root = Path(__file__).resolve().parents[2]
control = root / "rafcode/control"
manifest = control / "MANIFEST.sha256"
seen = set()
for row in manifest.read_text(encoding="utf-8").splitlines():
    digest, name = row.split("  ", 1)
    path = root / name
    if (len(digest) != 64 or name in seen or path.resolve() != path
            or not path.is_relative_to(root) or not path.is_file()
            or hashlib.sha256(path.read_bytes()).hexdigest() != digest):
        sys.exit("FAIL manifest: " + name)
    seen.add(name)
graph = json.loads((control / "ROUTES.json").read_text())
routes = {r["id"]: r for r in graph["routes"]}
if len(routes) != len(graph["routes"]):
    sys.exit("FAIL duplicate route")
required = {str(x.relative_to(root)) for folder in (control, root / "authorial/rafshield_l0")
            for x in folder.iterdir() if x.is_file() and x != manifest}
required.add("AGENTS.md")
if seen != required:
    sys.exit("FAIL manifest coverage")
active, done = set(), set()
def visit(key):
    if key in active or key not in routes:
        sys.exit("FAIL route cycle or missing dependency")
    if key in done:
        return
    active.add(key)
    for name in routes[key]["paths"]:
        path = root / name
        if path.resolve() != path or not path.is_relative_to(root) or not path.is_file():
            sys.exit("FAIL route path: " + name)
    for dep in routes[key]["depends"]:
        visit(dep)
    active.remove(key)
    done.add(key)
for key in routes:
    visit(key)
print("PASS_SCOPED manifest_files=%d routes=%d" % (len(seen), len(routes)))
