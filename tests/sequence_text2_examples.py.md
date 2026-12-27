---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: py
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/python.py\"\
    , line 96, in bundle\n    raise NotImplementedError\nNotImplementedError\n"
  code: "\"\"\"Build actual guide snippets and replay each batch's official sample\
    \ fixtures, if any.\"\"\"\nimport json\nimport os\nfrom pathlib import Path\n\
    import re\nimport subprocess\nimport sys\nimport tempfile\n\nroot=Path(__file__).resolve().parents[1]\n\
    number=sys.argv[1]\nif not re.fullmatch(r\"[0-9]{2}\",number):\n    raise ValueError(\"\
    expected a two-digit batch number\")\nbatch=\"text2_\"+number\nrows=json.loads((root/\"\
    .verify-helper/docs/static/_data/sequence_operations\"/(batch+\".json\")).read_text())\n\
    samples_path=root/\"tests\"/(\"sequence_\"+batch+\"_samples.json\")\nsamples=json.loads(samples_path.read_text())\
    \ if samples_path.exists() else {}\nwith tempfile.TemporaryDirectory() as scratch:\n\
    \    tmp=Path(scratch)\n    def build(src):\n        dst=tmp/\"program\"\n   \
    \     subprocess.run([os.environ.get(\"CXX\",\"g++\"),\"-std=c++20\",\"-O2\",\"\
    -Wall\",\"-Wextra\",\"-Werror\",\"-pedantic-errors\",\"-mno-avx\",\"-I\",str(root),str(src),\"\
    -o\",str(dst)],check=True)\n        return dst\n    common,funcs=[],[]\n    guides=sorted({row[\"\
    path\"] for row in rows})\n    for i,header in enumerate(guides):\n        doc=root/\"\
    docs/string\"/(Path(header).stem+\".md\")\n        snippet,=re.findall(r\"^~~~cpp\\\
    n(.*?)^~~~$\",doc.read_text(),re.M|re.S)\n        lines=snippet.splitlines()\n\
    \        common.extend(s for s in lines if s.startswith(\"#include\"))\n     \
    \   body=\"\\n\".join(s for s in lines if not s.startswith(\"#include\"))\n  \
    \      if body.count(\"int main()\")!=1:raise ValueError(str(doc))\n        funcs.append(body.replace(\"\
    int main()\",f\"void example_{i}()\"))\n    src=tmp/\"examples.cpp\"\n    src.write_text(\"\
    \\n\".join(common+funcs+[\"int main(){\",*(f\"example_{i}();\" for i in range(len(guides))),\"\
    }\"]))\n    subprocess.run([build(src)],check=True)\n    count=0\n    if samples:\n\
    \        exe=build(root/\"tests\"/(\"sequence_\"+batch+\"_samples.cpp\"))\n  \
    \      for slug,source in samples.items():\n            for sin,sout in source[\"\
    cases\"]:\n                result=subprocess.run([exe,slug],input=sin+\"\\n\"\
    ,capture_output=True,text=True,check=True)\n                if slug==\"abc284_f\"\
    \ and sout.strip()!=\"-1\":\n                    n,original=sin.split();word,cut=result.stdout.split();cut=int(cut)\n\
    \                    assert len(word)==int(n) and 0<=cut<=int(n) and word[:cut]+word[::-1]+word[cut:]==original\n\
    \                elif slug==\"arc127_b\":\n                    n,width=map(int,sin.split());\
    \ words=result.stdout.split()\n                    assert len(words)==len(set(words))==3*n\n\
    \                    assert all(len(w)==width and set(w)<=set(\"012\") for w in\
    \ words)\n                    assert all(column.count(c)==n for column in zip(*words)\
    \ for c in \"012\")\n                    assert max(words)==max(sout.split())\
    \  # compare optimal objective, not witness order\n                elif result.stdout.split()!=sout.split():raise\
    \ AssertionError((slug,sin,sout,result.stdout))\n                count+=1\nprint(f\"\
    {len(guides)} authored example programs and {count} official samples passed\"\
    )\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_text2_examples.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_examples.py
layout: document
redirect_from:
- /library/tests/sequence_text2_examples.py
- /library/tests/sequence_text2_examples.py.html
title: tests/sequence_text2_examples.py
---
