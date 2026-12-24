"""Compile each published example as a standalone TU; run the independent oracles."""
import json
import os
import re
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CXX = os.environ.get("CXX", "g++")
flags = [CXX, "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic-errors", "-I", str(ROOT)]
with tempfile.TemporaryDirectory() as tmp:
    program = Path(tmp) / "check"
    def run(source):
        subprocess.run([*flags, str(source), "-o", str(program)], check=True)
        subprocess.run([program], check=True)
    examples = 0
    for manifest in sorted((ROOT / ".verify-helper/docs/static/_data/sequence_operations").glob("multiset_*.json")):
        for row in json.loads(manifest.read_text()):
            header = Path(row["path"])
            guide = ROOT / "docs" / header.relative_to("daily").with_suffix(".md")
            authored = guide.read_text()
            assert "{{" not in authored and "{%" not in authored, ("Liquid token in guide", guide)
            for line in authored.splitlines():
                if line.lstrip().startswith("|"):
                    assert not re.search(r"\$[^$]*[|][^$]*\$", line), ("math pipe in table", guide)
            snippets = re.findall(r"^~~~cpp\n(.*?)^~~~\s*$", authored, re.S | re.M)
            assert snippets, guide
            for cpp in snippets:
                example = Path(tmp) / "example.cpp"
                example.write_text(cpp)
                run(example)
                examples += 1
    assert examples
    print(f"{examples} documented examples passed", flush=True)
    for oracle in sorted((ROOT / "tests").glob("sequence_operations_multiset_*.cpp")):
        run(oracle)
