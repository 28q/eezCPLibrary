---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/SubarrayFoldRuns.hpp
    title: "\u90E8\u5206\u914D\u5217\u306E GCD\u30FB\u30D3\u30C3\u30C8\u6F14\u7B97\
      \u306A\u3069\u3092\u7B49\u5024\u533A\u9593\u306B\u5727\u7E2E"
  - icon: ':warning:'
    path: daily/data-structure/DynamicGcdSubarrays.hpp
    title: "\u70B9\u4EE3\u5165\u4ED8\u304D\u30FBGCD \u304C\u6307\u5B9A\u5024\u306E\
      \u9023\u7D9A\u533A\u9593\u306E\u500B\u6570\u3068\u6700\u9577\u9577"
  - icon: ':warning:'
    path: fast/data-structure/OfflineSubarrayFoldCounts.hpp
    title: "\u533A\u9593\u5185\u306E\u90E8\u5206\u914D\u5217\u306E\u96C6\u7D04\u5024\
      \u304C\u6307\u5B9A\u5024\u30FB\u5024\u57DF\u3092\u6E80\u305F\u3059\u500B\u6570"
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
    \ \"../daily/data-structure/DynamicGcdSubarrays.hpp\"\n#include <chrono>\n#include\
    \ <cstdlib>\n#include <iostream>\n#include <map>\n#include <numeric>\n#include\
    \ <random>\n#include <tuple>\nusing I=std::int64_t;\nusing V=std::uint64_t;\n\
    using S=eez::fast::OfflineSubarrayFoldCounts<V>;\nusing Query=S::BandQuery;\n\
    const auto gg=[](V a,V b){return std::gcd(a,b);};\nstd::vector<I> direct(const\
    \ std::vector<V>& a,const std::vector<Query>& qs,int k=1,int u=1000000000){\n\
    \  std::vector<I> out(qs.size());\n  eez::daily::SubarrayFoldRuns<V,decltype(gg)>\
    \ fold(gg);\n  for(std::size_t i=0;i<qs.size();++i){\n    const auto [l,r,lo,hi]=qs[i];if(l==r||hi<lo)continue;\n\
    \    fold.clear();\n    for(int j=l;j<r;++j){\n      fold.append(a[j]);\n    \
    \  const int e=j-l+1;\n      for(const auto s:fold.runs()){\n        if(s.value<lo||s.value>hi)continue;\n\
    \        const int x=std::max(int(s.first),e-u),y=std::min(int(s.last),e-k+1);\n\
    \        if(x<y)out[i]+=y-x;\n      }\n    }\n  }\n  return out;\n}\nstd::vector<I>\
    \ fixed(const std::vector<V>& a,const std::vector<Query>& qs){\n  std::map<V,std::vector<int>>\
    \ group;\n  for(int i=0;i<int(qs.size());++i)if(qs[i].l<qs[i].r)group[qs[i].low].push_back(i);\n\
    \  std::vector<I> out(qs.size());\n  for(const auto& [x,is]:group){\n    eez::daily::DynamicGcdSubarrays\
    \ ds(a,x);\n    for(int i:is)out[i]=ds.query(qs[i].l,qs[i].r).count;\n  }\n  return\
    \ out;\n}\nstatic void stress(){\n    constexpr int n=200000;\n    std::mt19937_64\
    \ rng(22121001);\n    std::vector<V> a(n);for(auto& x:a)x=1+rng()%1000000000;\n\
    \    std::vector<Query> qs(n);\n    for(auto& q:qs){\n        q.l=rng()%(n-3000);q.r=q.l+3000+rng()%(n-q.l-2999);\n\
    \        q.low=0;q.high=1+rng()%1000000000;\n    }\n    auto t=std::chrono::steady_clock::now();\n\
    \    auto got=S::bands(a,qs,gg);\n    double ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count();\n\
    \    for(int i=0;i<n;++i){\n        I d=qs[i].r-qs[i].l;\n        if(got[i]<0\
    \ || got[i]>d*(d+1)/2)std::abort();\n        if(i%11111==0 && got[i]!=direct(a,{qs[i]})[0])std::abort();\n\
    \    }\n    std::cout<<\"ICPC-size synthetic N=Q=200000, \"<<ms<<\" ms, bounds\
    \ and 19 direct checks passed.\\n\";\n}\nint main(int argc,char**){\n    if(argc>1){stress();return\
    \ 0;}\n    std::mt19937_64 rng(91002387);\n    for(auto [n,qn,targets,shape,band]:std::vector<std::tuple<int,int,int,int,bool>>{\n\
    \       {16000,3200,96,0,false},{16000,3200,96,1,false},\n       {14000,2400,96,0,true},{14000,2400,96,1,true},{14000,2400,96,2,true},\n\
    \       {18000,1,9,0,true}\n    }){\n        std::vector<V> a(n);for(auto& x:a)x=1+rng()%500;\n\
    \        std::vector<Query> qs(qn);\n        for(auto& q:qs){\n            q.l=rng()%(n/2);q.r=shape==0?q.l+n/3+rng()%(n/8):shape==1?q.l+1+rng()%12:q.l+1+rng()%420;\n\
    \            q.low=1+rng()%targets;q.high=band?q.low+rng()%25:q.low;\n       \
    \     if(band && rng()%5==0)q.low=0;\n        }\n        // All methods return\
    \ the full vector of exact counts for this contract.\n        std::vector<I> expect=direct(a,qs);\n\
    \        const int npaths=band?2:3;\n        std::vector<double> elapsed[3];\n\
    \        for(int p=0;p<5;++p)for(int t=0;t<npaths;++t){\n            int path=(p+t)%npaths;\n\
    \            auto start=std::chrono::steady_clock::now();\n            auto ans=path==0?direct(a,qs):path==1?S::bands(a,qs,gg):fixed(a,qs);\n\
    \            elapsed[path].push_back(std::chrono::duration<double,std::milli>(\n\
    \                std::chrono::steady_clock::now()-start).count());\n         \
    \   if(ans!=expect)std::abort();\n        }\n        for(int j=0;j<npaths;++j)std::sort(elapsed[j].begin(),elapsed[j].end());\n\
    \        std::cout<<\"N \"<<n<<\" Q \"<<qn<<\" shape \"<<shape<<\" band \"<<band\n\
    \                 <<\" direct \"<<elapsed[0][2]<<\" ms offline \"<<elapsed[1][2]<<\"\
    \ ms\";\n        if(!band)std::cout<<\" existing-fixed-target \"<<elapsed[2][2]<<\"\
    \ ms\";\n        std::cout<<std::endl;\n    }\n}\n"
  dependsOn:
  - fast/data-structure/OfflineSubarrayFoldCounts.hpp
  - daily/algorithm/SubarrayFoldRuns.hpp
  - daily/data-structure/DynamicGcdSubarrays.hpp
  isVerificationFile: false
  path: benchmarks/offline_subarray_fold_counts.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:18:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/offline_subarray_fold_counts.cpp
layout: document
redirect_from:
- /library/benchmarks/offline_subarray_fold_counts.cpp
- /library/benchmarks/offline_subarray_fold_counts.cpp.html
title: benchmarks/offline_subarray_fold_counts.cpp
---
