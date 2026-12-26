"""Exercise selection against real Git revisions in a disposable tiny fixture."""
from pathlib import Path
import json
import subprocess
import sys
import tempfile
source=Path(__file__).with_name("range2_select.py")
with tempfile.TemporaryDirectory() as t:
    root=Path(t)
    def run(*args):return subprocess.check_output(args,cwd=root,text=True,stderr=subprocess.DEVNULL).strip()
    def write(path,content):
        p=root/path;p.parent.mkdir(parents=True,exist_ok=True);p.write_text(content)
    run("git","init","-q");run("git","config","user.name","fixture");run("git","config","user.email","fixture@example.invalid")
    write("tests/sequence_transforms/range2_select.py",source.read_text())
    libpath="daily/algorithm/";manifest=".verify-helper/docs/static/_data/sequence_operations/range2_"
    for i in (1,2):
        write(libpath+f"H{i}.hpp",'#include "sub/Helper.inc"\n' if i==1 else "// independent\n")
        write(manifest+f"0{i}.json",json.dumps([{"id":f"op{i}","path":libpath+f"H{i}.hpp"}]))
    write(libpath+"sub/Helper.inc",'#include "Nested.inc"\n')
    write(libpath+"sub/Nested.inc","// dependency\n")
    section=".verify-helper/docs/static/_data/sequence_operation_sections/range.json"
    groups=[{"id":"category1","label":"A","ids":["op1"]},{"id":"category2","label":"B","ids":["op2"]}]
    write(section,json.dumps(groups))
    run("git","add",".");run("git","commit","-qm","base");base=run("git","rev-parse","HEAD")
    def check(path,expected,delete=False):
        if path==section:
            groups[1]["label"]="B2"
            write(section,json.dumps(groups))
        elif delete:(root/path).unlink()
        else:
            p=root/path
            write(path,(p.read_text() if p.exists() else "")+("\n" if path.endswith(".json") else "# fixture edit\n"))
        run("git","add","-A");run("git","commit","-qm","change")
        got=json.loads(run(sys.executable,"tests/sequence_transforms/range2_select.py",base));assert got==expected,(path,got,expected)
        run("git","switch","--detach","-q",base)
    check(libpath+"sub/Nested.inc",["01"])
    check("tests/sequence_transforms/range2_02_samples.cpp",["02"])
    check("docs/algorithm/H2.md",["02"])
    check("docs/algorithm/Unrelated.md",[])
    check(manifest+"02.json",["02"])
    check(section,["02"])
    check(libpath+"sub/Nested.inc",["01","02"],delete=True)
    check("tests/sequence_transforms/range2_examples.py",["01","02"])
    assert json.loads(run(sys.executable,"tests/sequence_transforms/range2_select.py","all"))==["01","02"]
print("9 selector fixtures passed, including a deleted transitive dependency")
