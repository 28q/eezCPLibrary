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
  code: "import math\nimport random\nimport subprocess\nimport sys\n\nrng = random.Random(139049)\n\
    lo64 = -(1 << 63)\nhi64 = (1 << 63) - 1\nu64 = (1 << 64) - 1\n\ndef constrain(state,\
    \ a, b, mod):\n    lo, hi, r, p = state\n    if p == 0:\n        return state\n\
    \    g = math.gcd(a, mod)\n    if b % g:\n        return lo, hi, 0, 0\n    q =\
    \ mod // g\n    target = (b // g) * pow(a // g, -1, q) % q if q > 1 else 0\n \
    \   d = math.gcd(p, q)\n    if (target-r) % d:\n        return lo, hi, 0, 0\n\
    \    reduced = q // d\n    k = ((target-r)//d) * pow(p//d, -1, reduced) % reduced\
    \ if reduced > 1 else 0\n    new_p = p*reduced\n    return lo, hi, (r+p*k)%new_p,\
    \ new_p\n\ndef report(state, query, k):\n    lo, hi, r, p = state\n    f = lo+(r-lo)%p\
    \ if p else hi+1\n    if f > hi:\n        return \"0 0 0 NONE 0\"\n    count =\
    \ 1+(hi-f)//p\n    value = str(f+k*p) if k < count else \"NONE\"\n    hit = int(lo\
    \ <= query <= hi and (query-r)%p == 0)\n    return f\"{f} {p if count > 1 else\
    \ 0} {count} {value} {hit}\"\n\ndef check(exe):\n    rows=[]; expected=[]; updates=rollbacks=wide=0\n\
    \    for case in range(1800):\n        if case%4 == 0: lo,hi=lo64,hi64\n     \
    \   elif case%4 == 1: lo,hi=hi64-100,hi64\n        elif case%4 == 2: lo,hi=lo64,lo64+100\n\
    \        else:lo,hi=-200,200\n        hist=[]; state=(lo,hi,0,1)\n        ops=[]\n\
    \        for j in range(66):\n            op=rng.randrange(10)\n            probe=rng.choice([lo64,hi64,0,lo,hi,rng.randrange(-220,221)])\n\
    \            k=rng.choice([0,1,10,u64,rng.randrange(301)])\n            if j==0\
    \ and case%4==0:\n                a,b,m=0,0,1\n                seq=f\"s {a} {b}\
    \ {m}\";updates+=1\n                hist.append(state);state=constrain(state,a,b,m)\n\
    \            elif case==0 and j in (1,2):\n                m=(1<<63) if j==1 else\
    \ u64\n                seq=f\"u 1 0 {m}\";updates+=1\n                hist.append(state);state=constrain(state,1,0,m)\n\
    \            elif op<=2:\n                token=rng.randrange(len(hist)+1)\n \
    \               seq=f\"r {token}\";rollbacks+=1\n                if token<len(hist):\n\
    \                    state=hist[token];hist=hist[:token]\n            elif op==3:\n\
    \                a=rng.choice([lo64,hi64,rng.randrange(-250,250)])\n         \
    \       b=rng.choice([lo64,hi64,rng.randrange(-250,250)])\n                seq=f\"\
    c {a} {b}\";updates+=1\n                hist.append(state);state=(max(state[0],a),min(state[1],b),*state[2:])\n\
    \            else:\n                m=rng.choice([1,2,4,17,2**63,u64,u64-58,1+rng.randrange(u64)])\n\
    \                if m>100:wide+=1\n                if op%2:\n                \
    \    x=rng.choice([lo64,hi64,0,lo,hi,rng.randrange(-250,250)])\n             \
    \       a=rng.choice([0,1,2,u64,rng.getrandbits(64)])\n                    b=(a*x)%m\n\
    \                    seq=f\"u {a} {b} {m}\"\n                else:\n         \
    \           a=rng.choice([0,1,-2,lo64,hi64,rng.randrange(-100,101)])\n       \
    \             b=rng.choice([0,1,-3,lo64,hi64,rng.randrange(-100,101)])\n     \
    \               seq=f\"s {a} {b} {m}\"\n                updates+=1;hist.append(state);state=constrain(state,a,b,m)\n\
    \            ops.append(f\"{seq} {probe} {k}\")\n            expected.append(report(state,probe,k))\n\
    \        rows.append(f\"{lo} {hi} {len(ops)}\\n\"+\"\\n\".join(ops)+\"\\n\")\n\
    \    raw=\"\".join(rows).encode()\n    got=subprocess.check_output([exe],input=raw).decode().splitlines()\n\
    \    assert len(got)==len(expected)\n    for i,(a,b) in enumerate(zip(got,expected)):\n\
    \        assert a==b,(i,a,b)\n    print(f\"{len(got)} states, {updates} updates,\
    \ {rollbacks} rollbacks, {wide} wide moduli\")\nif __name__ == \"__main__\":\n\
    \    check(sys.argv[1])\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/bounded_affine_congruences.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/bounded_affine_congruences.py
layout: document
redirect_from:
- /library/tests/bounded_affine_congruences.py
- /library/tests/bounded_affine_congruences.py.html
title: tests/bounded_affine_congruences.py
---
