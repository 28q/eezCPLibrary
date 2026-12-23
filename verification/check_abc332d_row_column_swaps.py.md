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
    - https://atcoder.jp/contests/abc332/tasks/abc332_d?lang=en
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/python.py\"\
    , line 96, in bundle\n    raise NotImplementedError\nNotImplementedError\n"
  code: "#!/usr/bin/env python3\n\"\"\"Run the four official ABC332 D sample inputs\
    \ locally; not an online submission.\"\"\"\nimport subprocess\nimport sys\n\n\
    def cases():\n    # https://atcoder.jp/contests/abc332/tasks/abc332_d?lang=en\n\
    \    a = [[1+r*5+c for c in range(5)] for r in range(4)]\n    yield a, [[a[i][j]\
    \ for j in [0,2,1,4,3]] for i in [0,2,1,3]], 3\n    yield [[1,1],[1,1]], [[1,1],[1,1000000000]],\
    \ -1\n    a = [[8,1,6],[3,5,7],[4,9,2]]\n    yield a, a, 0\n    a = [\n      \
    \  [710511029,136397527,763027379,644706927,447672230],\n        [979861204,57882493,442931589,951053644,152300688],\n\
    \        [43971370,126515475,962139996,541282303,834022578],\n        [312523039,506696497,664922712,414720753,304621362],\n\
    \        [325269832,191410838,286751784,732741849,806602693],\n    ]\n    yield\
    \ a, [r[::-1] for r in reversed(a)], 20\n\ndef main(exe):\n    for i,(a,b,want)\
    \ in enumerate(cases(),1):\n        rows=[[len(a),len(a[0])],*a,*b]\n        text=''.join('\
    \ '.join(map(str,row))+'\\n' for row in rows)\n        got=subprocess.run([exe],input=text,text=True,capture_output=True,check=True).stdout.split()\n\
    \        if got != [str(want)]:\n            raise RuntimeError(f'ABC332 D sample\
    \ {i}: expected {want}, got {got}')\n    print('ABC332 D: 4/4 official samples\
    \ (local driver)',flush=True)\n\nif __name__=='__main__':\n    main(sys.argv[1])\n"
  dependsOn: []
  isVerificationFile: false
  path: verification/check_abc332d_row_column_swaps.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verification/check_abc332d_row_column_swaps.py
layout: document
redirect_from:
- /library/verification/check_abc332d_row_column_swaps.py
- /library/verification/check_abc332d_row_column_swaps.py.html
title: verification/check_abc332d_row_column_swaps.py
---
