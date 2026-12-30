---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/dp/DisjointSubarrayCardinalityProfile.hpp
    title: "\u4E92\u3044\u306B\u7D20\u306A\u90E8\u5206\u914D\u5217\u3092\u3061\u3087\
      \u3046\u3069 k \u500B\u9078\u3076\u6700\u5927\u548C\uFF08\u5168 k\uFF09"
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
    \ fast/dp/DisjointSubarrayCardinalityProfile.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../fast/dp/DisjointSubarrayCardinalityProfile.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <random>\nusing S=eez::fast::DisjointSubarrayCardinalityProfile;\n\
    using I=S::I64;using W=S::Wide;using V=std::vector<I>;\nconstexpr W inf=W(1)<<120;\n\
    static std::vector<W> subset_brute(const V& a){\n    const int n=int(a.size());\n\
    \    std::vector<W> best(n+1,-inf);\n    for(int mask=0;mask<(1<<n);++mask){\n\
    \        int runs=0,items=0;W value=0;\n        for(int i=0;i<n;++i)if(mask>>i&1){\n\
    \            ++items;value+=a[i];\n            if(!i || !(mask>>(i-1)&1))++runs;\n\
    \        }\n        for(int k=runs;k<=items;++k)best[k]=std::max(best[k],value);\n\
    \    }\n    return best;\n}\nstatic std::vector<W> rolling(const V& a) {\n   \
    \ int n=int(a.size());\n    std::vector<W> prev(n+1),now(n+1,-inf),out(n+1);\n\
    \    for(int k=1;k<=n;++k){\n        W end=-inf;now[k-1]=-inf;\n        for(int\
    \ i=k;i<=n;++i){\n            end=std::max(end,prev[i-1])+a[i-1];\n          \
    \  now[i]=std::max(now[i-1],end);\n        }\n        out[k]=now[n];prev.swap(now);\n\
    \    }\n    return out;\n}\nstatic W reproduce(const V& a,const std::vector<S::Segment>&\
    \ plan){\n    int end=0;W score=0;\n    for(auto [l,r]:plan){\n        assert(end<=l\
    \ && l<r && r<=int(a.size()));\n        for(int i=l;i<r;++i)score+=a[i];\n   \
    \     end=r;\n    }\n    return score;\n}\nstatic void check(const V& a,const\
    \ std::vector<W>& ref){\n    const S s(a), only(a,false);\n    int n=int(a.size());W\
    \ best=0;\n    assert(s.size()==n && int(s.exact_scores().size())==n+1);\n   \
    \ for(int k=n;k>=0;--k){\n        assert(s.exact_score(k)==ref[k] && only.exact_score(k)==ref[k]);\n\
    \        auto x=s.plan_exact(k);\n        assert(int(x.size())==k && reproduce(a,x)==ref[k]);\n\
    \    }\n    for(int k=0;k<=n;++k){\n        best=std::max(best,ref[k]);\n    \
    \    assert(s.at_most(k)==best);\n    }\n    for(I fee:{I(INT64_MIN),I(-9),I(-1),I(0),I(1),I(12),I(INT64_MAX)})for(int\
    \ cap:{0,n/3,n,n+1}){\n        int arg=0;W worth=0;\n        for(int k=0;k<=std::min(n,cap);++k){\n\
    \            W v=ref[k]-W(k)*fee;\n            if(v>worth){arg=k;worth=v;}\n \
    \       }\n        auto p=s.with_fee(fee,cap),q=only.with_fee(fee,cap);\n    \
    \    assert(p.segments==arg && p.score==worth && q.segments==arg && q.score==worth);\n\
    \    }\n}\nint main(){\n    for(int n=0,q=1;n<=7;++n,q*=3)for(int i=0;i<q;++i){\n\
    \        V a(n);int z=i;\n        for(int j=0;j<n;++j){a[j]=z%3-1;z/=3;}\n   \
    \     check(a,subset_brute(a));\n    }\n    std::mt19937_64 rng(1871902);\n  \
    \  for(int t=0;t<2400;++t){\n        V a(rng()%12);\n        for(auto& p:a)p=I(rng()%21)-10;\n\
    \        if(t%7==0 && !a.empty())a[0]=INT64_MIN;\n        if(t%9==0 && !a.empty())a.back()=INT64_MAX;\n\
    \        check(a,subset_brute(a));\n    }\n    for(int t=0;t<220;++t){\n     \
    \   V a(40+rng()%124);\n        for(auto& p:a){\n            p=I(rng()%400)-215;\n\
    \            if(t%7==0 && rng()%3==0)p=0;\n            if(t%13==0 && rng()%4==0)p=p<0?INT64_MIN:INT64_MAX;\n\
    \        }\n        check(a,rolling(a));\n    }\n    {\n        int n=100001,p=(n+1)/2;\n\
    \        V a(n);\n        for(int i=0;i<n;++i)a[i]=i%2?-1:1;\n        const S\
    \ x(a);assert(x.peak_cardinality()==p && x.exact_score(n)==1);\n        for(int\
    \ k:{1,23,p-1,p,p+1,n}){\n            W y=k<=p?k:2*p-k;\n            assert(x.exact_score(k)==y\
    \ && reproduce(a,x.plan_exact(k))==y);\n        }\n        assert(x.with_fee(1).segments==0);\n\
    \        assert(x.with_fee(-2).segments==n);\n    }\n    {\n        V a{0,INT64_MIN,0,INT64_MAX,0,INT64_MIN,0,0};\n\
    \        check(a,subset_brute(a));\n        S s(a,false);\n        assert(s.plan_exact(0).empty());\n\
    \        bool caught=false;\n        try{(void)s.plan_exact(1);}catch(const std::logic_error&){caught=true;}\n\
    \        assert(caught);caught=false;\n        try{(void)s.exact_score(9);}catch(const\
    \ std::out_of_range&){caught=true;}\n        assert(caught);caught=false;\n  \
    \      try{(void)s.with_fee(0,-1);}catch(const std::invalid_argument&){caught=true;}\n\
    \        assert(caught);\n    }\n    std::cout<<\"5680 exhaustive/random subset,\
    \ 220 rolling optima, all witnesses and signed fees passed\\n\";\n}\n"
  dependsOn:
  - fast/dp/DisjointSubarrayCardinalityProfile.hpp
  isVerificationFile: false
  path: tests/disjoint_subarray_cardinality_profile.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:56:27+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/disjoint_subarray_cardinality_profile.cpp
layout: document
redirect_from:
- /library/tests/disjoint_subarray_cardinality_profile.cpp
- /library/tests/disjoint_subarray_cardinality_profile.cpp.html
title: tests/disjoint_subarray_cardinality_profile.cpp
---
