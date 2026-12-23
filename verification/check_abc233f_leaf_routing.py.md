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
    - https://atcoder.jp/contests/abc233/tasks/abc233_f
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/python.py\"\
    , line 96, in bundle\n    raise NotImplementedError\nNotImplementedError\n"
  code: "\"\"\"Run a compiled adapter locally. Source: https://atcoder.jp/contests/abc233/tasks/abc233_f\n\
    The first three fixtures are official sample inputs. Remaining instances are independently\
    \ generated.\n\"\"\"\nimport random\nimport subprocess\nimport sys\n\ndef check(exe,\
    \ p, edges, expected=None):\n    n = len(p)\n    # Evaluate reachability separately,\
    \ using the invariant on each component.\n    adj = [[] for _ in p]\n    for a,\
    \ b in edges:\n        adj[a].append(b)\n        adj[b].append(a)\n    seen =\
    \ [False] * n\n    feasible = True\n    bound = 0\n    for r in range(n):\n  \
    \      if seen[r]:\n            continue\n        comp = [r]\n        seen[r]\
    \ = True\n        for u in comp:\n            for v in adj[u]:\n             \
    \   if not seen[v]:\n                    comp.append(v)\n                    seen[v]\
    \ = True\n        feasible &= sorted(p[i] for i in comp) == sorted(i + 1 for i\
    \ in comp)\n        bound += len(comp) * (len(comp) - 1) // 2\n    rows = [str(n),\
    \ \" \".join(map(str, p)), str(len(edges))]\n    rows.extend(f\"{a+1} {b+1}\"\
    \ for a, b in edges)\n    raw = subprocess.check_output([exe], input=(\"\\n\"\
    .join(rows) + \"\\n\").encode())\n    vals = list(map(int, raw.split()))\n   \
    \ if not feasible:\n        assert vals == [-1]\n        return -1\n    k, *ids\
    \ = vals\n    assert 0 <= k <= bound <= 500_000 and k == len(ids)\n    if expected\
    \ is not None:\n        assert k == expected\n    a = p[:]\n    for day in ids:\n\
    \        assert 1 <= day <= len(edges)\n        u, v = edges[day-1]\n        a[u],\
    \ a[v] = a[v], a[u]\n    assert a == list(range(1, n+1))\n    return k\n\ndef\
    \ main(exe):\n    samples = [\n        ([5,3,2,4,6,1], [(0,4),(4,5),(0,1),(1,2)]),\n\
    \        ([3,4,1,2,5], [(0,2),(1,4)]),\n        ([1,2,3,4], [(0,1),(0,2),(0,3),(1,2),(1,3),(2,3)]),\n\
    \    ]\n    print(\"official sample counts:\", [check(exe, p, e) for p,e in samples])\n\
    \    n = 1000\n    line = [(i-1,i) for i in range(1,n)]\n    order = [v for i\
    \ in range(n//2) for v in (i,n-1-i)]\n    p = [0] * n\n    for i,u in enumerate(order):\n\
    \        p[u] = order[(i+1) % n] + 1\n    stress = check(exe, p, line, 499001)\n\
    \    reverse = check(exe, list(range(n,0,-1)), line, 499500)\n    rng = random.Random(3314501)\n\
    \    total = 2\n    for j in range(30):\n        edges = [(rng.randrange(i), i)\
    \ for i in range(1,n)]\n        rng.shuffle(edges)\n        p = list(range(1,n+1))\n\
    \        rng.shuffle(p)\n        check(exe, p, edges)\n        total += 1\n  \
    \  for j in range(5):\n        stride = 1+j\n        edges = [(i-stride,i) for\
    \ i in range(stride,n)]\n        p = list(range(1,n+1))\n        for r in range(stride):\n\
    \            part = p[r::stride]\n            rng.shuffle(part)\n            p[r::stride]\
    \ = part\n        check(exe, p, edges)\n        total += 1\n        if stride\
    \ > 1:\n            p[0],p[1] = p[1],p[0]\n            assert check(exe,p,edges)\
    \ == -1\n            total += 1\n    dense = [(i,j) for i in range(n) for j in\
    \ range(i+1,n)][:200000]\n    p = list(range(n,0,-1))\n    check(exe,p,dense)\n\
    \    print(f\"N=1000 local-checker cases: {total+1}; old-cap counterexample {stress};\
    \ sharp reversal bound {reverse}\")\n\nif __name__ == \"__main__\":\n    main(sys.argv[1])\n"
  dependsOn: []
  isVerificationFile: false
  path: verification/check_abc233f_leaf_routing.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verification/check_abc233f_leaf_routing.py
layout: document
redirect_from:
- /library/verification/check_abc233f_leaf_routing.py
- /library/verification/check_abc233f_leaf_routing.py.html
title: verification/check_abc233f_leaf_routing.py
---
