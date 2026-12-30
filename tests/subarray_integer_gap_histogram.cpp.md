---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/data-structure/SubarrayIntegerGapHistogram.hpp
    title: "\u90E8\u5206\u914D\u5217\u306E min\uFF5Emax \u306B\u73FE\u308C\u306A\u3044\
      \u6574\u6570\u306E\u500B\u6570\u5206\u5E03"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/data-structure/SubarrayIntegerGapHistogram.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../fast/data-structure/SubarrayIntegerGapHistogram.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <random>\n#include <set>\nusing S=eez::fast::SubarrayIntegerGapHistogram;\n\
    using I=S::I64;using W=S::Wide;using V=std::vector<I>;\nstatic V brute(const V&\
    \ a,int k,S::Options o){\n    V out(std::size_t(k)+1);\n    int n=int(a.size());\n\
    \    for(int l=0;l<n;++l){\n        std::set<I> vals;\n        for(int r=l;r<n\
    \ && r-l<o.max_length;++r){\n            vals.insert(a[r]);\n            int len=r-l+1,\
    \ d=int(vals.size());\n            if(len>=o.min_length && len-d<=o.max_duplicate_surplus){\n\
    \                W gap=W(*vals.rbegin())-*vals.begin()+1-d;\n                if(gap<=k)++out[int(gap)];\n\
    \            }\n        }\n    }\n    return out;\n}\nstatic void check(const\
    \ V& a,int k,S::Options o={}){\n    assert(S::solve(a,k,o)==brute(a,k,o));\n}\n\
    static I length_count(int n,int l,int u){\n    if(u<l)return 0;\n    return I(u-l+1)*(2*I(n)+2-l-u)/2;\n\
    }\nint main(){\n    for(int n=0,p=1;n<=7;++n,p*=3)for(int idx=0;idx<p;++idx){\n\
    \        V a(n);int z=idx;\n        for(auto& x:a){x=z%3==2?5:z%3;z/=3;}\n   \
    \     check(a,4);\n        check(a,4,{2,5,1});\n    }\n    std::mt19937_64 rng(1228741);\n\
    \    for(int j=0;j<2600;++j){\n        int n=(j%6==0 ? 1 : j%3==0 ? 40 : 65)+rng()%49;\n\
    \        int amax=j%5==0?2:j%5==1?12:j%5==2?15:43;\n        V a(n);\n        for(auto&\
    \ v:a) v=I(rng()%amax)-amax/2;\n        if(j%7==0){a[0]=INT64_MIN;a[n-1]=INT64_MAX;}\n\
    \        if(j%11==0)for(int i=0;i<n;++i)a[i]=I(i)*1009;\n        int l=1+rng()%20,u=l+rng()%52,d=rng()%60,k=rng()%17;\n\
    \        if(j%4==0){l=1;u=INT32_MAX;d=INT32_MAX;}\n        if(j%9==0)u=std::max(l,13);\n\
    \        check(a,k,{l,u,d});\n    }\n    int n=85000;V a(n,7);\n    assert(S::solve(a,3)==V({I(n)*(n+1)/2,0,0,0}));\n\
    \    assert(S::solve(a,3,{5,19,11})==V({length_count(n,5,12),0,0,0}));\n    std::iota(a.begin(),a.end(),I(-2000000000000));\n\
    \    assert(S::solve(a,2)==V({I(n)*(n+1)/2,0,0}));\n    std::reverse(a.begin(),a.end());\n\
    \    assert(S::solve(a,2,{9,1050,0})==V({length_count(n,9,1050),0,0}));\n    for(int\
    \ i=0;i<n;++i)a[i]=INT64_MIN+I(i)*1000000;\n    a[n-1]=INT64_MAX;\n    assert(S::solve(a,8)[0]==n);\n\
    \    assert(S::solve(a,0,{2,INT32_MAX,0})[0]==0);\n    assert(S::solve(V{0,2,1},2)==V({5,1,0}));\n\
    \    assert(S::solve(V{INT64_MIN,INT64_MAX},1)==V({2,0}));\n    assert(S::solve(V{0,1},2,{3,5,9})==V({0,0,0}));\n\
    \    auto length_error=[](const V& v,int k,S::Options o){\n        bool ok=false;\n\
    \        try{(void)S::solve(v,k,o);}catch(const std::length_error&){ok=true;}\n\
    \        assert(ok);\n    };\n    length_error(a,13,{1,INT32_MAX,INT32_MAX,13});\n\
    \    length_error(a,3,{1,INT32_MAX,INT32_MAX,50});\n    length_error(V{4},INT32_MAX,{});\n\
    \    bool invalid=false;\n    try{(void)S::solve(V{},0,{3,2,-1});}catch(const\
    \ std::invalid_argument&){invalid=true;}\n    assert(invalid);\n    std::cout<<\"\
    6560 ternary configurations, 2600 independent set oracles, and large/width/guard\
    \ cases passed\\n\";\n}\n"
  dependsOn:
  - fast/data-structure/SubarrayIntegerGapHistogram.hpp
  isVerificationFile: false
  path: tests/subarray_integer_gap_histogram.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:56:27+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/subarray_integer_gap_histogram.cpp
layout: document
redirect_from:
- /library/tests/subarray_integer_gap_histogram.cpp
- /library/tests/subarray_integer_gap_histogram.cpp.html
title: tests/subarray_integer_gap_histogram.cpp
---
