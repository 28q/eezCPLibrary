"""Compile every copied guide example (one header per TU), then the independent oracle."""
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
catalog = root / ".verify-helper/docs/static/_data/sequence_operations/range_08.json"
rows = json.loads(catalog.read_text())
flags = [os.getenv("CXX", "c++"), "-std=c++20", "-Wall", "-Wextra", "-Werror", "-pedantic", "-O2", "-I", str(root)]
with tempfile.TemporaryDirectory() as temporary:
    d = Path(temporary)
    assert len(rows) == len({row["id"] for row in rows}) == 10
    for row in rows:
        path = Path(row["path"])
        assert (root / path).is_file()
        text = (root / "docs" / path.relative_to("daily").with_suffix(".md")).read_text()
        snippets = re.findall(r"^~~~cpp\n(.*?)^~~~$", text, re.M | re.S)
        assert snippets, path
        for snippet in snippets:
            assert "{{" not in snippet and "{%" not in snippet, f"Liquid would modify C++ in {path}"
            (d/"example.cpp").write_text(snippet)
            subprocess.run([*flags, str(d/"example.cpp"), "-o", str(d/"ex")], check=True)
            subprocess.run([str(d/"ex")], check=True)
    subprocess.run([*flags, str(root/"tests/sequence_transforms/range_08.cpp"), "-o", str(d/"test")], check=True)
    subprocess.run([str(d/"test")], check=True)
