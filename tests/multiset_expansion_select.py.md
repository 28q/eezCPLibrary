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
  code: "\"\"\"Determine multiset test batches affected by one PR; no external dependencies.\"\
    \"\"\nimport json\nfrom pathlib import Path\nimport re\nimport subprocess\nimport\
    \ sys\n\nroot=Path(__file__).resolve().parents[1]\nmanifest_dir=root/\".verify-helper/docs/static/_data/sequence_operations\"\
    \ncommon={\"tests/multiset_expansion_select.py\",\"tests/check_multiset_expansion.py\"\
    ,\".github/workflows/sequence-multiset-expansion.yml\",\"tests/multiset_expansion_selection_test.py\"\
    }\ndef dependencies(header):\n    pending=[header];seen=set()\n    while pending:\n\
    \        cur=pending.pop()\n        if cur in seen:continue\n        seen.add(cur)\n\
    \        for dep in re.findall(r'^#\\s*include\\s*\"([^\"]+)\"',(root/cur).read_text(),re.M):\n\
    \            target=((root/cur).parent/dep).resolve()\n            if target.is_file()\
    \ and target.is_relative_to(root):\n                pending.append(str(target.relative_to(root)))\n\
    \    return seen\n\nforce=len(sys.argv)<2 or sys.argv[1]==\"all\"\nif not force:\n\
    \    diff=subprocess.check_output([\"git\",\"diff\",\"--name-only\",\"-z\",sys.argv[1],\"\
    HEAD\"],cwd=root)\n    changed=set(diff.decode().split(\"\\0\"))\n    # A removed\
    \ or renamed shared include is no longer discoverable from the\n    # new checkout.\
    \ Be conservative instead of silently skipping a batch.\n    deleted=subprocess.check_output([\"\
    git\",\"diff\",\"--no-renames\",\"--diff-filter=D\",\"--name-only\",\"-z\",sys.argv[1],\"\
    HEAD\"],cwd=root)\n    force=bool(changed & common) or any(p.startswith((\"daily/\"\
    ,\"docs/algorithm/\",\"tests/multiset_expansion\",\".verify-helper/docs/static/_data/sequence_operations/multiset2_\"\
    )) for p in deleted.decode().split(\"\\0\"))\nsection=\".verify-helper/docs/static/_data/sequence_operation_sections/multiset.json\"\
    \nmoved=set()\nif not force and section in changed:\n    def locations(groups):return\
    \ {id:(g[\"id\"],g[\"label\"]) for g in groups for id in g[\"ids\"]}\n    old=subprocess.run([\"\
    git\",\"show\",sys.argv[1]+\":\"+section],cwd=root,capture_output=True,text=True)\n\
    \    if old.returncode:force=True\n    else:\n        before=locations(json.loads(old.stdout));after=locations(json.loads((root/section).read_text()))\n\
    \        moved={i for i in before.keys()|after.keys() if before.get(i)!=after.get(i)}\n\
    selected=[]\nfor manifest in sorted(manifest_dir.glob(\"multiset2_[0-9][0-9].json\"\
    )):\n    batch=manifest.stem[-2:]\n    if force:\n        selected.append(batch);continue\n\
    \    match={str(manifest.relative_to(root))}\n    operations=json.loads(manifest.read_text())\n\
    \    for row in operations:\n        header=row[\"path\"]\n        match.update(dependencies(header))\n\
    \        match.add(\"docs/algorithm/\"+Path(header).stem+\".md\")\n    if any(row.get(\"\
    id\") in moved for row in operations) or changed & match or any(p.startswith(\"\
    tests/multiset_expansion_\"+batch) for p in changed):selected.append(batch)\n\
    print(json.dumps(selected))\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/multiset_expansion_select.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_select.py
layout: document
redirect_from:
- /library/tests/multiset_expansion_select.py
- /library/tests/multiset_expansion_select.py.html
title: tests/multiset_expansion_select.py
---
