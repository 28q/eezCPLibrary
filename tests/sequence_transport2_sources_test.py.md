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
  code: "\"\"\"Reject normalized contest ID collisions between this transport expansion\
    \ and the catalog.\"\"\"\nimport json\nfrom pathlib import Path\nimport re\nimport\
    \ unicodedata\n\nroot = Path(__file__).resolve().parents[1]\nfolder = root / \"\
    .verify-helper/docs/static/_data/sequence_operations\"\ndef tag(alias):\n    s\
    \ = re.sub(\"[^a-z0-9]\", \"\", unicodedata.normalize(\"NFKC\", alias).casefold())\n\
    \    s = re.sub(\"^leetcode\", \"lc\", s)\n    return s if re.fullmatch(r\"(?:(?:abc|agc|arc|ahc)\\\
    d+[a-z]|(?:lc|uva|cses)\\d+|cf\\d+[a-z]\\d*|usaco\\d{4}[a-z0-9]+)\", s) else None\n\
    assert tag(\"ABC164 E\") == tag(\"\uFF21\uFF22\uFF23\uFF11\uFF16\uFF14\uFF25\"\
    ) == tag(\"ABC164E\")\nassert tag(\"LeetCode 882\") == tag(\"LC-882\")\nassert\
    \ tag(\"CSES 1195\") == tag(\"CSES1195\")\nrecords = {}\nfor path in folder.glob(\"\
    *.json\"):\n    for row in json.loads(path.read_text()):\n        for key in {tag(x)\
    \ for x in row[\"aliases\"]} - {None}:\n            records.setdefault(key, []).append((row[\"\
    id\"],path.stem.startswith(\"transport2_\")))\nfor key, rows in records.items():\n\
    \    if any(is_new for _,is_new in rows):\n        assert len(rows)==1, (\"duplicate\
    \ normalized source id\", key, rows)\nprint(\"contest ID cross-check passed\"\
    )\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transport2_sources_test.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport2_sources_test.py
layout: document
redirect_from:
- /library/tests/sequence_transport2_sources_test.py
- /library/tests/sequence_transport2_sources_test.py.html
title: tests/sequence_transport2_sources_test.py
---
