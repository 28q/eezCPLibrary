---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: py
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://codeforces.com/problemset/problem/733/C
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/python.py\"\
    , line 96, in bundle\n    raise NotImplementedError\nNotImplementedError\n"
  code: "\"\"\"Replay official CF733C input fixtures and large constructed controls;\
    \ no network.\"\"\"\nimport random\nimport subprocess\nimport sys\n\n\ndef check(binary,\
    \ p, q, reachable):\n    def line(a):\n        return \" \".join(map(str, a))\n\
    \n    data = f\"{len(p)}\\n{line(p)}\\n{len(q)}\\n{line(q)}\\n\"\n    result =\
    \ subprocess.run([binary], input=data, text=True, capture_output=True,\n     \
    \                       check=True, timeout=10).stdout.split()\n    if not reachable:\n\
    \        assert result == [\"NO\"], result\n        return\n    assert result\
    \ and result[0] == \"YES\"\n    assert len(result) == 1 + 2 * (len(p) - len(q))\n\
    \    current = p.copy()\n    for offset in range(1, len(result), 2):\n       \
    \ eater = int(result[offset]) - 1\n        d = result[offset + 1]\n        assert\
    \ d in (\"L\", \"R\")\n        victim = eater + (1 if d == \"R\" else -1)\n  \
    \      assert 0 <= eater < len(current) and 0 <= victim < len(current)\n     \
    \   assert current[eater] > current[victim]\n        current[eater] += current[victim]\n\
    \        del current[victim]\n    assert current == q\n\n\ndef main(binary):\n\
    \    # https://codeforces.com/problemset/problem/733/C\n    check(binary, [1,\
    \ 2, 2, 2, 1, 2], [5, 5], True)\n    check(binary, [1, 2, 3, 4, 5], [15], True)\n\
    \    check(binary, [1, 1, 1, 3, 3], [2, 1, 6], False)\n    rng = random.Random(733)\n\
    \    for _ in range(20):\n        p = [rng.randint(1, 300) for _ in range(500)]\n\
    \        q = p.copy()\n        for _ in range(rng.randrange(0, 500)):\n      \
    \      candidates = [i for i in range(1, len(q)) if q[i-1] != q[i]]\n        \
    \    if not candidates:\n                break\n            j = rng.choice(candidates)\n\
    \            q[j-1:j+1] = [q[j-1]+q[j]]\n        check(binary, p, q, True)\n \
    \       check(binary, p, [q[0]+1, *q[1:]], False)\n    print(\"CF733C: 3 official\
    \ input fixtures + 40 generated N=500 cases, stdout replay passed\")\n\n\nif __name__\
    \ == \"__main__\":\n    main(sys.argv[1])\n"
  dependsOn: []
  isVerificationFile: false
  path: verification/check_cf733c_strict_absorption.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verification/check_cf733c_strict_absorption.py
layout: document
redirect_from:
- /library/verification/check_cf733c_strict_absorption.py
- /library/verification/check_cf733c_strict_absorption.py.html
title: verification/check_cf733c_strict_absorption.py
---
