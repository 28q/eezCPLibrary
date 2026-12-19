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
  code: "\"\"\"Check greedy prefixes with Python's arbitrary-precision rational arithmetic.\"\
    \"\"\nfrom fractions import Fraction\nfrom random import Random\nfrom subprocess\
    \ import run\nimport sys\n\nUINT64_MAX = (1 << 64) - 1\n\n\ndef expected(p, q,\
    \ budget):\n    integer = p // q\n    rest = Fraction(p, q) - integer\n    denominators\
    \ = []\n    status = 0\n    while rest:\n        if len(denominators) == budget:\n\
    \            status = 1\n            break\n        d = -(rest.denominator //\
    \ -rest.numerator)\n        # Verify the greedy condition by independent rational\
    \ comparisons.\n        assert Fraction(1, d) <= rest < Fraction(1, d - 1)\n \
    \       reduced_next = rest - Fraction(1, d)\n        if reduced_next.denominator\
    \ > UINT64_MAX:\n            status = 2\n            break\n        denominators.append(d)\n\
    \        rest = reduced_next\n    assert all(a < b for a, b in zip(denominators,\
    \ denominators[1:]))\n    assert (integer + sum(Fraction(1, d) for d in denominators)\
    \ + rest\n            == Fraction(p, q))\n    return [integer, rest.numerator,\
    \ rest.denominator, status, *denominators]\n\n\nrng = Random(2450300)\ncases =\
    \ [(p, q, budget) for p in range(57) for q in range(1, 56) for budget in (0, 1,\
    \ 4, 64)]\ncases += [(rng.getrandbits(64), rng.getrandbits(64) or 1, rng.randrange(12))\n\
    \          for _ in range(1000)]\ncases += [(rng.randrange(1, 1 << 18), rng.randrange(1,\
    \ 1 << 18), 64)\n          for _ in range(1000)]\ncases += [(1, UINT64_MAX, 64),\
    \ (2, UINT64_MAX, 64), (6, 7, 2),\n          (UINT64_MAX, 1, 0), (0, UINT64_MAX,\
    \ 0), (5, 121, 64),\n          (UINT64_MAX-1, UINT64_MAX, 64)]\n# The product\
    \ q*d can exceed uint64 even though the reduced remainder fits.\ncases += [(3,\
    \ 8_999_999_998, 64), (3, 8_999_999_998, 1)]\nq = 37 * ((1 << 36) - 1)\ncases\
    \ += [(38, q-delta, 64) for delta in range(200)]\ninput_text = ''.join(f'{p} {q}\
    \ {budget}\\n' for p, q, budget in cases)\ngot = run([sys.argv[1]], input=input_text,\
    \ capture_output=True, text=True, check=True).stdout.splitlines()\nassert len(got)\
    \ == len(cases)\nstatus_counts = [0, 0, 0]\nfor line, (p, q, budget) in zip(got,\
    \ cases):\n    want = expected(p, q, budget)\n    assert list(map(int, line.split()))\
    \ == want, (p, q, budget, line, want)\n    status_counts[want[3]] += 1\nassert\
    \ all(status_counts)\nprint(f\"{len(cases)} cases: complete/limited/overflow =\
    \ {status_counts}\")\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/daily_greedy_egyptian_fraction.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_greedy_egyptian_fraction.py
layout: document
redirect_from:
- /library/tests/daily_greedy_egyptian_fraction.py
- /library/tests/daily_greedy_egyptian_fraction.py.html
title: tests/daily_greedy_egyptian_fraction.py
---
