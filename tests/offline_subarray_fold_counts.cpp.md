---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/SubarrayFoldRuns.hpp
    title: "\u90E8\u5206\u914D\u5217\u306E GCD\u30FB\u30D3\u30C3\u30C8\u6F14\u7B97\
      \u306A\u3069\u3092\u7B49\u5024\u533A\u9593\u306B\u5727\u7E2E"
  - icon: ':warning:'
    path: fast/data-structure/OfflineSubarrayFoldCounts.hpp
    title: "\u4F4D\u7F6E\u533A\u9593\u3054\u3068\u306E\u90E8\u5206\u914D\u5217 fold\
      \ \u306E\u4EF6\u6570\uFF08\u5024\u6307\u5B9A\u30FB\u5024\u57DF\u6307\u5B9A\uFF09"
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
    \ fast/data-structure/OfflineSubarrayFoldCounts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../fast/data-structure/OfflineSubarrayFoldCounts.hpp\"\n#include\
    \ <array>\n#include <cassert>\n#include <iostream>\n#include <numeric>\n#include\
    \ <random>\nusing U=std::uint64_t;\nusing I=std::int64_t;\nusing S=eez::fast::OfflineSubarrayFoldCounts<U>;\n\
    static const auto gcd_op=[](U a,U b){return std::gcd(a,b);};\n\ntemplate<class\
    \ T,class Op> static void check(const std::vector<T>& a,\n     const std::vector<typename\
    \ eez::fast::OfflineSubarrayFoldCounts<T>::BandQuery>& qs,\n     Op op,typename\
    \ eez::fast::OfflineSubarrayFoldCounts<T>::Options opts={}){\n    using F=eez::fast::OfflineSubarrayFoldCounts<T>;\n\
    \    auto result=F::bands(a,qs,op,opts);\n    std::vector<typename F::ExactQuery>\
    \ exact;\n    for(auto q:qs)exact.push_back({q.l,q.r,q.low});\n    auto discrete=F::exact(a,exact,op,opts);\n\
    \    for(std::size_t j=0;j<qs.size();++j){\n        auto q=qs[j];I ans=0,eq=0;\n\
    \        for(int l=q.l;l<q.r;++l){\n            T v=a[l];\n            for(int\
    \ r=l;r<q.r && r-l<opts.max_length;++r){\n                if(r>l)v=op(v,a[r]);\n\
    \                if(r-l+1>=opts.min_length){\n                    if(q.low<=v\
    \ && v<=q.high)++ans;\n                    if(v==q.low)++eq;\n               \
    \ }\n            }\n        }\n        assert(result[j]==ans && discrete[j]==eq);\n\
    \    }\n}\nint main(){\n    const auto bor=[](U x,U y){return x|y;};\n    const\
    \ auto band=[](U x,U y){return x&y;};\n    // Encode functions on {0,1,2} by their\
    \ three images, compose in input order.\n    const auto compose=[](U f,U g){\n\
    \        constexpr std::array<U,3> p={1,3,9};U v=0;\n        for(int i=0;i<3;++i){U\
    \ fi=f/p[i]%3;v+=p[i]*(g/p[fi]%3);}\n        return v;\n    };\n    std::mt19937_64\
    \ rng(4438109);\n    for(int n=0,p=1;n<=5;++n,p*=4)for(int x=0;x<p;++x){\n   \
    \     std::vector<U>a(n);int z=x;\n        for(auto& v:a){v=z%4;z/=4;}\n     \
    \   std::vector<S::BandQuery> qs;\n        for(int l=0;l<=n;++l)for(int r=l;r<=n;++r)\n\
    \            qs.push_back({l,r,U(l%3),U(r%4)});\n        check(a,qs,gcd_op,{1,5});\n\
    \        check(a,qs,bor,{2,4});\n    }\n    for(int j=0;j<1200;++j){\n       \
    \ int n=1+rng()%53;\n        std::vector<U>a(n);\n        for(auto& v:a)v=j%6?U(rng()%97):rng();\n\
    \        if(j%13==0){a[0]=0;a.back()=UINT64_MAX;}\n        std::vector<S::BandQuery>\
    \ q(15+rng()%47);\n        for(auto& v:q){\n            int l=rng()%(n+1),r=l+rng()%(n-l+1);\n\
    \            U x=j%6?U(rng()%100):rng(),y=j%6?U(rng()%100):rng();\n          \
    \  if(j%4==0)x=0;\n            if(j%3==0)y=UINT64_MAX;\n            v={l,r,x,y};\n\
    \        }\n        int k=1+rng()%12,u=k+rng()%29;\n        if(j%4==0)check(a,q,gcd_op,{k,u});\n\
    \        else if(j%4==1)check(a,q,bor,{k,u});\n        else if(j%4==2)check(a,q,band,{k,u});\n\
    \        else {for(auto& v:a)v%=27;check(a,q,compose,{k,u});}\n    }\n    for(int\
    \ j=0;j<83;++j){\n        using F=eez::fast::OfflineSubarrayFoldCounts<I>;\n \
    \       int n=95+rng()%185;\n        std::vector<I>a(n);\n        for(auto& v:a)v=I(rng()%11)-5;\n\
    \        a[0]=INT64_MIN;a[n-1]=INT64_MAX;\n        std::vector<F::BandQuery> q(48);\n\
    \        for(int i=0;i<int(q.size());++i){\n            int l=i%3?rng()%(n/4):0,r=i%3?n-rng()%(n/4):n;\n\
    \            q[i]={l,r,i%3?I(rng()%11)-5:INT64_MIN,i%2?I(rng()%11)-5:INT64_MAX};\n\
    \        }\n        const auto min_op=[](I x,I y){return std::min(x,y);};\n  \
    \      check(a,q,min_op,{3,63});\n    }\n    {\n        // ICPC Vietnam National\
    \ 2022 GCD query: positions converted to half-open.\n        const std::vector<U>\
    \ a{3,9,6,2,8,4};\n        const std::vector<S::BandQuery> q{ {0,5,0,3}, {1,4,0,3},\
    \ {0,5,0,4}, {1,6,0,2}, {0,6,0,1} };\n        assert(S::bands(a,q,gcd_op)==std::vector<I>({12,4,12,9,6}));\n\
    \    }\n    {\n        int n=180000;\n        std::vector<U> a(n,0);\n       \
    \ std::vector<S::BandQuery> q(20,{0,n,0,1});\n        q[1]={1,n,1,UINT64_MAX};\
    \ q[3]={8000,n-10,0,11};\n        auto v=S::bands(a,q,gcd_op);\n        assert(v[0]==I(n)*(n+1)/2\
    \ && !v[1]);\n        I width=n-10-8000;\n        assert(v[3]==width*(width+1)/2);\n\
    \    }\n    bool caught=false;\n    try{(void)S::bands(std::vector<U>(80,1),std::vector<S::BandQuery>(5,{0,80,0,3}),gcd_op,{1,80,80,2});}\n\
    \        catch(const std::length_error&){caught=true;}\n    assert(caught);caught=false;\n\
    \    try{(void)S::exact(std::vector<U>(80,1),std::vector<S::ExactQuery>(5,{0,80,1}),gcd_op,{1,80,3,999});}\n\
    \        catch(const std::length_error&){caught=true;}\n    assert(caught);caught=false;\n\
    \    try{(void)S::bands(std::vector<U>{1},std::vector<S::BandQuery>{ {1,0,10,0}\
    \ },gcd_op);}\n        catch(const std::out_of_range&){caught=true;}\n    assert(caught);caught=false;\n\
    \    try{(void)S::exact(std::vector<U>{1},{},gcd_op,{0,200});}\n        catch(const\
    \ std::invalid_argument&){caught=true;}\n    assert(caught);\n    std::cout<<\"\
    2730 exhaustive alphabet batches, 1283 random batches, official sample, large\
    \ counts and guard cases passed\\n\";\n}\n"
  dependsOn:
  - fast/data-structure/OfflineSubarrayFoldCounts.hpp
  - daily/algorithm/SubarrayFoldRuns.hpp
  isVerificationFile: false
  path: tests/offline_subarray_fold_counts.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:18:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/offline_subarray_fold_counts.cpp
layout: document
redirect_from:
- /library/tests/offline_subarray_fold_counts.cpp
- /library/tests/offline_subarray_fold_counts.cpp.html
title: tests/offline_subarray_fold_counts.cpp
---
