"""Build actual guide snippets and replay each batch's official sample fixtures, if any."""
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

root=Path(__file__).resolve().parents[1]
number=sys.argv[1]
if not re.fullmatch(r"[0-9]{2}",number):
    raise ValueError("expected a two-digit batch number")
batch="text2_"+number
rows=json.loads((root/".verify-helper/docs/static/_data/sequence_operations"/(batch+".json")).read_text())
samples_path=root/"tests"/("sequence_"+batch+"_samples.json")
samples=json.loads(samples_path.read_text()) if samples_path.exists() else {}
with tempfile.TemporaryDirectory() as scratch:
    tmp=Path(scratch)
    def build(src):
        dst=tmp/"program"
        subprocess.run([os.environ.get("CXX","g++"),"-std=c++20","-O2","-Wall","-Wextra","-Werror","-pedantic-errors","-mno-avx","-I",str(root),str(src),"-o",str(dst)],check=True)
        return dst
    common,funcs=[],[]
    guides=sorted({row["path"] for row in rows})
    for i,header in enumerate(guides):
        doc=root/"docs/string"/(Path(header).stem+".md")
        snippet,=re.findall(r"^~~~cpp\n(.*?)^~~~$",doc.read_text(),re.M|re.S)
        lines=snippet.splitlines()
        common.extend(s for s in lines if s.startswith("#include"))
        body="\n".join(s for s in lines if not s.startswith("#include"))
        if body.count("int main()")!=1:raise ValueError(str(doc))
        funcs.append(body.replace("int main()",f"void example_{i}()"))
    src=tmp/"examples.cpp"
    src.write_text("\n".join(common+funcs+["int main(){",*(f"example_{i}();" for i in range(len(guides))),"}"]))
    subprocess.run([build(src)],check=True)
    count=0
    if samples:
        exe=build(root/"tests"/("sequence_"+batch+"_samples.cpp"))
        for slug,source in samples.items():
            for sin,sout in source["cases"]:
                result=subprocess.run([exe,slug],input=sin+"\n",capture_output=True,text=True,check=True)
                if slug=="abc284_f" and sout.strip()!="-1":
                    n,original=sin.split();word,cut=result.stdout.split();cut=int(cut)
                    assert len(word)==int(n) and 0<=cut<=int(n) and word[:cut]+word[::-1]+word[cut:]==original
                elif slug=="arc127_b":
                    n,width=map(int,sin.split()); words=result.stdout.split()
                    assert len(words)==len(set(words))==3*n
                    assert all(len(w)==width and set(w)<=set("012") for w in words)
                    assert all(column.count(c)==n for column in zip(*words) for c in "012")
                    assert max(words)==max(sout.split())  # compare optimal objective, not witness order
                elif result.stdout.split()!=sout.split():raise AssertionError((slug,sin,sout,result.stdout))
                count+=1
print(f"{len(guides)} authored example programs and {count} official samples passed")
