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
  code: "\"\"\"Compile the actual guide examples, then run independent operation-level\
    \ oracles.\"\"\"\nimport json\nimport os\nfrom pathlib import Path\nimport re\n\
    import subprocess\nimport tempfile\n\nroot = Path(__file__).resolve().parents[2]\n\
    manifest = root / \".verify-helper/docs/static/_data/sequence_operations/transport2_24.json\"\
    \ncxx = os.environ.get(\"CXX\", \"g++\")\nwith tempfile.TemporaryDirectory() as\
    \ tmp:\n    cases = []\n    calls = []\n    for i, row in enumerate(json.loads(manifest.read_text())):\n\
    \        guide = root / \"docs/algorithm\" / (Path(row[\"path\"]).stem + \".md\"\
    )\n        snippets = re.findall(r\"~~~cpp\\n(.*?)\\n~~~\", guide.read_text(),\
    \ re.S)\n        assert len(snippets) == 1, guide\n        cases.append(snippets[0].replace(\"\
    int main() {\",f\"void example_{i}() {{\"))\n        calls.append(f\"example_{i}();\"\
    )\n    examples = Path(tmp) / \"examples.cpp\"\n    examples.write_text(\"\\n\"\
    .join([*cases, \"int main(){\" + \"\".join(calls) + \"}\"]))\n    for src in (examples,\
    \ root/\"tests/sequence_transport/batch2_24.cpp\"):\n        exe = Path(tmp)/\"\
    check\"\n        subprocess.run([cxx,\"-I\",str(root),\"-std=c++20\",\"-O2\",\"\
    -Wall\",\"-Wextra\",\"-Werror\",\"-pedantic\",str(src),\"-o\",str(exe)], check=True)\n\
    \        subprocess.run([str(exe)],check=True)\n\n    official = Path(tmp) / \"\
    official\"\n    subprocess.run([cxx, \"-std=c++20\", \"-O2\", \"-Wall\", \"-Wextra\"\
    , \"-Werror\", \"-pedantic\",\n                    \"-I\", str(root), str(root\
    \ / \"tests/sequence_transport/official2_24.cpp\"),\n                    \"-o\"\
    , str(official)], check=True)\n    fixtures = json.loads((root / \"tests/sequence_transport/official2_24.json\"\
    ).read_text())\n    for slug, samples in fixtures.items():\n        for i, sample\
    \ in enumerate(samples, 1):\n            output = subprocess.run([str(official),\
    \ slug], input=sample[\"Input\"], text=True,\n                               \
    \     capture_output=True, check=True).stdout\n            if slug==\"abc345_f\"\
    :\n                words = output.split(); example = sample[\"Output\"].split()\n\
    \                assert words[0].lower()==example[0].lower()\n               \
    \ if words[0].lower()==\"yes\":\n                    nums=list(map(int,sample[\"\
    Input\"].split())); n,m,k=nums[:3]\n                    used=list(map(int,words[2:]));\
    \ assert len(used)==int(words[1])<=m\n                    assert len(set(used))==len(used)\n\
    \                    status=[False]*(n+1)\n                    for road in used:\n\
    \                        assert 1<=road<=m\n                        a,b=nums[3+2*(road-1):5+2*(road-1)]\n\
    \                        status[a]^=True;status[b]^=True\n                   \
    \ assert sum(status)==k\n            elif slug==\"abc267_f\":\n              \
    \  x=list(map(int,sample[\"Input\"].split())); n=x[0]; adj=[[] for _ in range(n)]\n\
    \                for a,b in zip(x[1:2*n-1:2],x[2:2*n-1:2]):\n                \
    \    adj[a-1].append(b-1);adj[b-1].append(a-1)\n                got=list(map(int,output.split()));assert\
    \ len(got)==x[2*n-1]\n                for j,stop in enumerate(got):\n        \
    \            s,k=x[2*n+2*j]-1,x[2*n+2*j+1];ds=[-1]*n;ds[s]=0;stack=[s]\n     \
    \               for v in stack:\n                        for u in adj[v]:\n  \
    \                          if ds[u]<0:ds[u]=ds[v]+1;stack.append(u)\n        \
    \            if stop==-1:assert k not in ds\n                    else:assert 1<=stop<=n\
    \ and ds[stop-1]==k\n            else:\n                assert output.split()\
    \ == sample[\"Output\"].split(), (slug, i, output)\n    print(sum(map(len, fixtures.values())),\
    \ \"official samples passed\")\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transport/check_batch2_24.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/check_batch2_24.py
layout: document
redirect_from:
- /library/tests/sequence_transport/check_batch2_24.py
- /library/tests/sequence_transport/check_batch2_24.py.html
title: tests/sequence_transport/check_batch2_24.py
---
