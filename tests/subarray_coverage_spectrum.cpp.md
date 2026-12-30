---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/data-structure/SubarrayCoverageSpectrum.hpp
    title: "\u90E8\u5206\u914D\u5217\u306E\u51FA\u73FE\u56DE\u6570\u6761\u4EF6\u5225\
      \u306E\u500B\u6570\u30FB\u9577\u3055\u7D71\u8A08\u30FBMEX \u5206\u5E03"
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
    \ fast/data-structure/SubarrayCoverageSpectrum.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../fast/data-structure/SubarrayCoverageSpectrum.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <map>\n#include <random>\nusing S=eez::fast::SubarrayCoverageSpectrum;\n\
    using I=S::I64;using W=S::Wide;using V=std::vector<I>;\nusing R=std::vector<S::Requirement>;\n\
    struct Gold {I n=0;W l=0,sq=0,w=0;};\nstatic void small(const V& a,const R& req,const\
    \ V& left,const V& right){\n    int n=int(a.size()),m=int(req.size());\n    std::vector<Gold>\
    \ gold(m+1);\n    V mex(n+1);std::vector<W> weighted_mex(n+1);\n    for(int l=0;l<n;++l){\n\
    \        std::map<I,int> freq;\n        for(int r=l;r<n;++r){\n            ++freq[a[r]];\n\
    \            int x=0;while(freq[x]>0)++x;\n            W w=W(left[l])*right[r];\n\
    \            ++mex[x];weighted_mex[x]+=w;\n            for(int k=0;k<=m;++k){\n\
    \                if(k && freq[req[k-1].symbol]<req[k-1].min_count)break;\n   \
    \             ++gold[k].n;gold[k].l+=r-l+1;\n                gold[k].sq+=W(r-l+1)*(r-l+1);gold[k].w+=w;\n\
    \            }\n        }\n    }\n    assert(S::mex_histogram(a)==mex);\n    assert(S::mex_weighted_histogram(a,left,right)==weighted_mex);\n\
    \    auto count=S::count(a,req);auto moments=S::moments(a,req);\n    auto w=S::weighted(a,req,left,right);\n\
    \    for(int i=0;i<=m;++i){\n        auto p=moments[i];auto g=gold[i];\n     \
    \   assert(count[i]==g.n && p.count==g.n && p.total_length==g.l && p.total_squared_length==g.sq\
    \ && w[i]==g.w);\n    }\n}\nstatic I sliding(const V& a,const R& req,int k) {\n\
    \    std::map<I,int> want,have;for(int j=0;j<k;++j)want[req[j].symbol]=req[j].min_count;\n\
    \    int remaining=k,r=0,n=int(a.size());I ans=0;\n    for(int l=0;l<n;++l){\n\
    \        while(r<n && remaining){\n            const I x=a[r++];auto q=want.find(x);\n\
    \            if(q!=want.end() && ++have[x]==q->second)--remaining;\n        }\n\
    \        if(remaining)break;\n        ans+=n-std::max(l+1,r)+1;\n        const\
    \ I x=a[l];auto q=want.find(x);\n        if(q!=want.end() && have[x]--==q->second)++remaining;\n\
    \    }\n    return ans;\n}\nint main(){\n    for(int n=0;n<=7;++n)for(int mask=0;mask<(1<<n);++mask){\n\
    \        V a(n),l(n),r(n);for(int i=0;i<n;++i){a[i]=(mask>>i)&1;l[i]=2-i;r[i]=a[i]?3:-2;}\n\
    \        small(a,R{ {0,1},{1,1} },l,r);\n        small(a,R{ {1,2},{0,2},{2,1}\
    \ },l,r);\n    }\n    std::mt19937_64 gen(612122007);\n    for(int t=0;t<1200;++t){\n\
    \        int n=gen()%32,m=gen()%17,sigma=1+gen()%17;\n        I origin=t%5==0?INT64_MIN:t%6==0?INT64_MAX-32:0;\n\
    \        V a(n),l(n),r(n);R req(m);\n        for(auto& x:a)x=origin+I(gen()%sigma);\n\
    \        for(auto& x:l)x=I(gen()%15)-9;\n        for(auto& x:r)x=I(gen()%19)-6;\n\
    \        for(int j=0;j<m;++j)req[j]={origin+j,1+int(gen()%3)};\n        std::shuffle(req.begin(),req.end(),gen);\n\
    \        small(a,req,l,r);\n    }\n    for(int n:{64,65,4096,4097,8999,266221}){\n\
    \        int sigma=n<100?5:35;\n        V a(n);R req(sigma);\n        for(auto&\
    \ x:a)x=gen()%sigma;\n        for(int j=0;j<sigma;++j)req[j]={j,1+int(gen()%5)};\n\
    \        std::shuffle(req.begin(),req.end(),gen);\n        auto v=S::count(a,req);auto\
    \ moment=S::moments(a,req);\n        auto mex=S::mex_histogram(a);\n        for(int\
    \ k=0;k<=sigma;++k){\n            if(n>=100000 && k>8 && k<sigma-2)continue;\n\
    \            assert(v[k]==sliding(a,req,k) && v[k]==moment[k].count);\n      \
    \  }\n        if(n<100000){\n            R labels(sigma);\n            for(int\
    \ j=0;j<sigma;++j)labels[j]={j,1};\n            auto t=S::count(a,labels);\n \
    \           for(int k=0;k<sigma;++k)assert(mex[k]==t[k]-t[k+1]);\n           \
    \ assert(mex[sigma]==t[sigma]);\n        }\n        assert(std::accumulate(mex.begin(),mex.end(),I(0))==I(n)*(n+1)/2);\n\
    \    }\n    small(V{0,1},R{ {0,1},{1,1} },V{1,-1},V{1,-1});\n    small(V{0,0},R{\
    \ {0,2} },V{INT64_MAX,0},V{0,INT64_MIN});\n    small(V{0,1},R{ {0,1},{1,1} },V{INT64_MIN,0},V{INT64_MAX,1});\n\
    \    bool threw=false;\n    try{(void)S::weighted(V{0,1},R{},V{INT64_MAX,INT64_MIN},V{INT64_MIN,INT64_MIN});}\n\
    \        catch(const std::overflow_error&){threw=true;}\n    assert(threw);threw=false;\n\
    \    try{(void)S::count(V{},R{ {0,1},{0,2} });}catch(const std::invalid_argument&){threw=true;}\n\
    \    assert(threw);threw=false;\n    try{(void)S::moments(V{3},R{ {3,0} });}catch(const\
    \ std::invalid_argument&){threw=true;}\n    assert(threw);threw=false;\n    try{(void)S::weighted(V{3},R{},V{2},V{});}catch(const\
    \ std::invalid_argument&){threw=true;}\n    assert(threw);\n    std::cout<<\"\
    1710 exhaustive/signed/boundary oracles plus six multilevel-bitset sweeps passed\\\
    n\";\n}\n"
  dependsOn:
  - fast/data-structure/SubarrayCoverageSpectrum.hpp
  isVerificationFile: false
  path: tests/subarray_coverage_spectrum.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:44:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/subarray_coverage_spectrum.cpp
layout: document
redirect_from:
- /library/tests/subarray_coverage_spectrum.cpp
- /library/tests/subarray_coverage_spectrum.cpp.html
title: tests/subarray_coverage_spectrum.cpp
---
