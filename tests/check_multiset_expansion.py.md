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
  code: "\"\"\"Compile and run the authored examples and independent tests for expanded\
    \ bag operations.\"\"\"\nimport json\nimport math\nimport os\nfrom pathlib import\
    \ Path\nimport re\nimport sys\nimport subprocess\nimport tempfile\n\nroot = Path(__file__).resolve().parents[1]\n\
    flags = [os.environ.get(\"CXX\", \"g++\"), \"-std=c++20\", \"-O2\", \"-Wall\"\
    , \"-Wextra\", \"-Werror\", \"-pedantic-errors\", \"-I\", str(root)]\nmeta = root\
    \ / \".verify-helper/docs/static/_data\"\ncards = [r for p in sorted((meta / \"\
    sequence_operations\").glob(\"*.json\")) for r in json.loads(p.read_text())]\n\
    all_ids = [r[\"id\"] for r in cards]\nassert len(all_ids) == len(set(all_ids))\n\
    sections = json.loads((meta / \"sequence_operation_sections/multiset.json\").read_text())\n\
    members = [i for s in sections for i in s[\"ids\"]]\nassert len(members) == len(set(members))\
    \ and set(members) == {r[\"id\"] for r in cards if r[\"family\"] == \"multiset\"\
    }\nbatch = sys.argv[1] if len(sys.argv)>1 else None\nif batch and not re.fullmatch(r\"\
    [0-9]{2}\",batch): raise ValueError(batch)\nwith tempfile.TemporaryDirectory()\
    \ as d:\n    work = Path(d)\n    exe = work / \"run\"\n    def run(src):\n   \
    \     subprocess.run([*flags,str(src),\"-o\",str(exe)],check=True)\n        subprocess.run([str(exe)],check=True)\n\
    \    examples = []\n    for p in sorted((meta / \"sequence_operations\").glob(\"\
    multiset2_*.json\")):\n        if batch and p.stem[-2:]!=batch:continue\n    \
    \    for r in json.loads(p.read_text()):\n            h = Path(r[\"path\"]); assert\
    \ (root/h).is_file()\n            guide = (root / \"docs\" / h.relative_to(\"\
    daily\").with_suffix(\".md\")).read_text()\n            assert \"{{\" not in guide\
    \ and \"{%\" not in guide and r[\"title\"] in guide\n            snippets = re.findall(r\"\
    ^~~~cpp\\n(.*?)^~~~\\s*$\", guide, re.M|re.S)\n            assert snippets\n \
    \           for snippet in snippets:\n                example = work / \"example.cpp\"\
    ; example.write_text(snippet)\n                run(example); examples.append(r[\"\
    id\"])\n    assert examples\n    print(f\"{len(examples)} examples passed\",flush=True)\n\
    \    for p in sorted((root / \"tests\").glob(\"multiset_expansion_[0-9][0-9].cpp\"\
    )):\n        if not batch or p.stem[-2:]==batch:run(p)\n    for fixture in sorted((root\
    \ / \"tests\").glob(\"multiset_expansion_[0-9][0-9]_samples.json\")):\n      \
    \  if batch and fixture.stem.split(\"_\")[2]!=batch:continue\n        src=fixture.with_suffix(\"\
    .cpp\")\n        subprocess.run([*flags,str(src),\"-o\",str(exe)],check=True)\n\
    \        samples=0\n        for task,record in json.loads(fixture.read_text()).items():\n\
    \            for case,answer in record[\"cases\"]:\n                actual=subprocess.run([str(exe),task],input=case,capture_output=True,text=True,check=True).stdout\n\
    \                if record.get(\"validator\") == \"three-counter-witness\":\n\
    \                    words = case.split()\n                    n, *stock = map(int,\
    \ words[:4])\n                    out, expected = actual.split(), answer.split()\n\
    \                    assert out and out[0] == expected[0], (task,case,actual)\n\
    \                    if out[0] == \"No\":\n                        assert len(out)\
    \ == 1\n                    else:\n                        assert len(stock)==3\
    \ and len(out)==n+1 and len(words)==n+4\n                        for pair, dest\
    \ in zip(words[4:], out[1:]):\n                            assert len(dest)==1\
    \ and dest in pair, (task,case,actual)\n                            source = next(c\
    \ for c in pair if c != dest)\n                            stock[ord(source)-65]\
    \ -= 1\n                            stock[ord(dest)-65] += 1\n               \
    \             assert min(stock)>=0, (task,case,actual)\n                elif \"\
    rel_tol\" in record:\n                    assert len(actual.split())==1 and math.isclose(float(actual),float(answer),rel_tol=record[\"\
    rel_tol\"]),(task,case,actual,answer)\n                else:\n               \
    \     assert actual.split()==answer.split(),(task,case,actual,answer)\n      \
    \          samples+=1\n        print(f\"{samples} official input/output fixtures\
    \ passed ({fixture.stem})\",flush=True)\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/check_multiset_expansion.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/check_multiset_expansion.py
layout: document
redirect_from:
- /library/tests/check_multiset_expansion.py
- /library/tests/check_multiset_expansion.py.html
title: tests/check_multiset_expansion.py
---
