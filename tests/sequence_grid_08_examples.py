"""Compile the actual fences from each public guide and replay its example."""
import json
import os
import pathlib
import re
import subprocess
import tempfile

root = pathlib.Path(__file__).resolve().parents[1]
rows = json.loads((root / ".verify-helper/docs/static/_data/sequence_operations/grid_08.json").read_text())
assert len(rows) == len({row["id"] for row in rows}) == 10
with tempfile.TemporaryDirectory() as tmp:
    for row in rows:
        header = pathlib.Path(row["path"])
        guide = (root / "docs/algorithm" / header.with_suffix(".md").name).read_text()
        fences = re.findall(r"^~~~cpp\n(.*?)^~~~$", guide, re.M | re.S)
        assert len(fences) == 1 and header.name in fences[0]
        example = pathlib.Path(tmp) / "example.cpp"
        exe = pathlib.Path(tmp) / "example"
        example.write_text(fences[0])
        subprocess.run([os.environ.get("CXX", "g++"), "-std=c++20", "-O1", "-Wall", "-Wextra", "-Werror", "-pedantic-errors", "-mno-avx", "-I", str(root), str(example), "-o", str(exe)], check=True)
        subprocess.run([str(exe)], check=True)
print("10 published guide examples passed")
