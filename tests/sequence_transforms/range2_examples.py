"""Compile and run the exact C++ snippets linked from the chooser."""
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile
import sys

root = Path(__file__).resolve().parents[2]
batch = sys.argv[1] if len(sys.argv) > 1 else "01"
manifest = root / f".verify-helper/docs/static/_data/sequence_operations/range2_{batch}.json"
with tempfile.TemporaryDirectory() as tmp:
    for entry in json.loads(manifest.read_text()):
        guide = root / "docs/algorithm" / (Path(entry["path"]).stem + ".md")
        examples = re.findall(r"^~~~cpp\n(.*?)^~~~", guide.read_text(), re.M | re.S)
        assert examples, guide
        for code in examples:
            out = Path(tmp) / "example"
            subprocess.run([os.environ.get("CXX", "g++"), "-std=c++20", "-Wall", "-Wextra", "-Werror", "-pedantic-errors", "-I", str(root), "-x", "c++", "-", "-o", str(out)], input=code, text=True, check=True)
            subprocess.run([str(out)], check=True)
print("All catalog-linked guide examples passed")
