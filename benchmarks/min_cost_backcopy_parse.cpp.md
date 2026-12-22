---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  - icon: ':warning:'
    path: fast/string/MinCostBackcopyParse.hpp
    title: "\u8DDD\u96E2\u30FB\u9577\u3055\u5236\u9650\u4ED8\u304D\u306E\u6700\u5C0F\
      \u8CBB\u7528\u5F8C\u65B9\u30B3\u30D4\u30FC\u5206\u5272"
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
    \ fast/string/MinCostBackcopyParse.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../fast/string/MinCostBackcopyParse.hpp\"\n#include <chrono>\n\
    #include <cstdlib>\n#include <iostream>\n#include <random>\n#include <tuple>\n\
    using S=eez::fast::MinCostBackcopyParse;using I=S::I64;using W=S::Wide;\nusing\
    \ V=std::vector<I>;using T=std::vector<S::Tier>;\nstatic I reference(const V&\
    \ a,const V& w,const T& tiers){\n    int n=int(a.size());\n    std::optional<eez::daily::SuffixIndex>\
    \ idx;\n    for(auto t:tiers)if(t.max_distance-t.min_distance>=16){\n        idx.emplace(std::span<const\
    \ I>(a));break;\n    }\n    std::vector<I> d(n+1,std::numeric_limits<I>::max());\n\
    \    d[0]=0;\n    for(int p=0;p<n;++p){\n        d[p+1]=std::min(d[p+1],d[p]+w[p]);\n\
    \        for(auto t:tiers){\n            int far=std::min(n-p,t.max_length);\n\
    \            if(far<t.min_length)continue;\n            int best=0;\n        \
    \    int dlo=t.allow_overlap?t.min_distance:std::max(t.min_distance,t.min_length);\n\
    \            for(int src=std::max(0,p-t.max_distance);src<=p-dlo && best<far;++src){\n\
    \                const int limit=t.allow_overlap?far:std::min(far,p-src);\n  \
    \              if(limit<=best)continue;\n                int l=0;\n          \
    \      if(idx)l=std::min(idx->lce(src,p),limit);\n                else while(l<limit\
    \ && a[src+l]==a[p+l])++l;\n                best=std::max(best,l);\n         \
    \   }\n            I base=d[p]+t.base;\n            for(int l=t.min_length;l<=best;++l)\n\
    \                d[p+l]=std::min(d[p+l],base+t.per_symbol*l);\n        }\n   \
    \ }\n    return d[n];\n}\nint main(){\n    std::mt19937 rng(502571);\n    for(auto\
    \ [n,alpha,dlo,dhi,k,u,count,overlap]:std::vector<std::tuple<int,int,int,int,int,int,int,bool>>{\n\
    \        {12000,1,1,12000,3,12000,1,false},{7500,4,1,7500,3,7500,1,false},\n \
    \       {12000,4,1,12000,3,24,1,true},{12000,4,8,8,2,7,1,false},\n        {12000,4,8,14,2,7,1,false},{12000,1,100,3100,3,1000,3,false},\n\
    \        {16,10,4,7,2,5,1,true}\n    }){\n        V a(n),w(n);\n        for(auto&\
    \ x:a)x=rng()%alpha;\n        for(auto& x:w)x=int(rng()%31)-15;\n        T tiers;\n\
    \        for(int t=0;t<count;++t){\n            int shift=t*(dhi-dlo+1);\n   \
    \         tiers.push_back({dlo+shift,dhi+shift,k,u,2-t,t-1,overlap});\n      \
    \  }\n        const int reps=n<20?1000:1;\n        std::vector<double> elapsed[2];\n\
    \        auto one=[&](bool fast){\n            auto tic=std::chrono::steady_clock::now();W\
    \ s=0;\n            for(int i=0;i<reps;++i)\n                s+=fast?S::solve(a,w,tiers,{false}).cost:reference(a,w,tiers);\n\
    \            elapsed[fast].push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-tic).count()/reps);\n\
    \            return s;\n        };\n        for(int i=0;i<5;++i){auto x=one(i%2==0);auto\
    \ y=one(i%2!=0);if(x!=y)std::abort();}\n        std::sort(elapsed[0].begin(),elapsed[0].end());std::sort(elapsed[1].begin(),elapsed[1].end());\n\
    \        std::cout<<\"N=\"<<n<<\" alpha=\"<<alpha<<\" distance=\"<<dlo<<\"..\"\
    <<dhi<<\" tiers=\"<<count\n           <<\" overlap=\"<<overlap<<\" ref=\"<<elapsed[0][2]<<\"\
    \ ms fast=\"<<elapsed[1][2]\n           <<\" ms ratio=\"<<elapsed[0][2]/elapsed[1][2]<<std::endl;\n\
    \    }\n}\n"
  dependsOn:
  - fast/string/MinCostBackcopyParse.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: benchmarks/min_cost_backcopy_parse.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:26:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/min_cost_backcopy_parse.cpp
layout: document
redirect_from:
- /library/benchmarks/min_cost_backcopy_parse.cpp
- /library/benchmarks/min_cost_backcopy_parse.cpp.html
title: benchmarks/min_cost_backcopy_parse.cpp
---
