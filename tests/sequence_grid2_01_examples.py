"""Compile the actual user-facing README examples and replay archived public samples."""
import json
import os
import pathlib
import re
import subprocess
import tempfile

root = pathlib.Path(__file__).resolve().parents[1]
ops = json.loads((root / ".verify-helper/docs/static/_data/sequence_operations/grid2_01.json").read_text())
samples = json.loads((root / "tests/sequence_grid2_01_samples.json").read_text())
docs = [root / "docs/algorithm" / pathlib.Path(row["path"]).with_suffix(".md").name for row in ops]
with tempfile.TemporaryDirectory() as tmp:
    tmp = pathlib.Path(tmp)
    def build(src):
        exe = tmp / "program"
        subprocess.run([os.environ.get("CXX", "g++"), "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic-errors", "-mno-avx", "-I", str(root), str(src), "-o", str(exe)], check=True)
        return exe
    common, functions = [], []
    for i,doc in enumerate(docs):
        snippet, = re.findall(r"^~~~cpp\n(.*?)^~~~$",doc.read_text(),re.M|re.S)
        common += [line for line in snippet.splitlines() if line.startswith("#include")]
        body = "\n".join(line for line in snippet.splitlines() if not line.startswith("#include"))
        functions.append(body.replace("int main()",f"void example_{i}()"))
    src = tmp / "docs.cpp"
    src.write_text("\n".join(common+functions+["int main() {",*(f"example_{i}();" for i in range(len(docs))),"}"]))
    subprocess.run([build(src)],check=True)
    exe = build(root / "tests/sequence_grid2_01_samples.cpp")
    n = 0
    for slug,row in samples.items():
        for sin,sout in row["cases"]:
            got = subprocess.run([exe,slug],check=True,text=True,input=sin+"\n",capture_output=True)
            assert got.stdout.split() == sout.split(), (slug, sin, sout, got.stdout)
            n += 1
print(f"{len(docs)} actual documentation examples and {n} AtCoder official samples passed")
