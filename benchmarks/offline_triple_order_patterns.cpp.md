---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/data-structure/OfflineTripleOrderPatterns.hpp
    title: "\u533A\u9593\u5185\u306E\u6DFB\u5B57\u4E09\u3064\u7D44\u306E6\u7A2E\u985E\
      \u306E\u72ED\u7FA9\u5927\u5C0F\u9806\u5E8F\u30D1\u30BF\u30FC\u30F3\u6570"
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
    \ fast/data-structure/OfflineTripleOrderPatterns.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../fast/data-structure/OfflineTripleOrderPatterns.hpp\"\n#include\
    \ <chrono>\n#include <cstdlib>\n#include <iostream>\n#include <random>\n#include\
    \ <tuple>\nusing S=eez::fast::OfflineTripleOrderPatterns;\nusing Q=std::vector<S::Query>;using\
    \ M=S::Method;using W=S::Wide;\nstatic void stress() {\n    constexpr int n=100000,qn=60000;\n\
    \    std::mt19937_64 rng(6514422);\n    std::vector<int> a(n);Q q(qn);\n    for(auto&\
    \ v:a)v=rng()%14000;\n    for(auto& x:q){x.l=rng()%(n-2);x.r=x.l+3+rng()%(n-x.l-2);}\n\
    \    auto begin=std::chrono::steady_clock::now();\n    auto ans=S::solve(std::span<const\
    \ int>(a),q);\n    double ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-begin).count();\n\
    \    for(int i=0;i<qn;++i){\n        W n=q[i].r-q[i].l,sum=0;\n        for(W x:ans[i]){if(x<0)std::abort();sum+=x;}\n\
    \        if(sum>n*(n-1)*(n-2)/6)std::abort();\n        if(i%2713==0){\n      \
    \      const auto x=S::solve(std::span<const int>(a),Q{q[i]},M::direct);\n   \
    \         if(x[0]!=ans[i])std::abort();\n        }\n    }\n    std::cout<<\"N100000\
    \ Q60000 broad random \"<<ms<<\" ms, all count bounds + 23 direct checks passed\\\
    n\";\n    std::iota(a.begin(),a.end(),0);\n    begin=std::chrono::steady_clock::now();\n\
    \    ans=S::solve(std::span<const int>(a),q);\n    ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-begin).count();\n\
    \    for(int i=0;i<qn;++i){\n        W n=q[i].r-q[i].l;\n        if(ans[i]!=S::Counts({n*(n-1)*(n-2)/6,0,0,0,0,0}))std::abort();\n\
    \    }\n    std::cout<<\"N100000 Q60000 increasing \"<<ms<<\" ms, all exact bin\
    \ checks passed\\n\";\n}\nint main(int argc,char**){\n    if(argc>1){stress();return\
    \ 0;}\n    std::mt19937_64 rng(415729);\n    for(auto [n,qn,sigma,shape]:std::vector<std::tuple<int,int,int,int>>{\n\
    \        {18000,4200,4096,0},{32000,9000,32,0},\n        {18000,4200,4096,1},{26000,6000,5,2},{18000,6,4096,0},{26000,6000,56,3}\n\
    \    }){\n        std::vector<int> a(n);for(auto& v:a)v=rng()%sigma;\n       \
    \ Q q(qn);\n        for(auto& x:q){\n            x.l=rng()%(n/2);\n          \
    \  if(shape==0)x.r=x.l+n/3+rng()%(n/8);\n            if(shape==1)x.r=x.l+1+rng()%12;\n\
    \            if(shape==2)x.r=x.l+1+rng()%256;\n            if(shape==3){x.l=0;x.r=1+rng()%n;}\n\
    \        }\n        std::vector<double> time[3];\n        const M methods[]{M::direct,M::automatic,M::mo};\n\
    \        const int runs=shape==0 && qn>1000?3:5;\n        for(int i=0;i<runs;++i){\n\
    \            std::vector<S::Counts> answer[3];\n            for(int j=0;j<3;++j){\n\
    \                int route=(i+j)%3;\n                if(shape==3 && route==0)continue;\
    \ // not a fair shared-endpoint comparison\n                auto begin=std::chrono::steady_clock::now();\n\
    \                answer[route]=S::solve(std::span<const int>(a),q,methods[route]);\n\
    \                time[route].push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-begin).count());\n\
    \            }\n            if(answer[1]!=answer[2] || (shape!=3 && answer[0]!=answer[1]))std::abort();\n\
    \        }\n        for(auto& x:time)std::sort(x.begin(),x.end());\n        std::cout<<\"\
    N=\"<<n<<\" Q=\"<<qn<<\" sigma=\"<<sigma<<\" shape=\"<<shape;\n        if(shape!=3)std::cout<<\"\
    \ direct=\"<<time[0][runs/2]<<\" ms\";\n        std::cout<<\" auto=\"<<time[1][runs/2]<<\"\
    \ ms Mo=\"<<time[2][runs/2]<<\" ms\"<<std::endl;\n    }\n}\n"
  dependsOn:
  - fast/data-structure/OfflineTripleOrderPatterns.hpp
  isVerificationFile: false
  path: benchmarks/offline_triple_order_patterns.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:43:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/offline_triple_order_patterns.cpp
layout: document
redirect_from:
- /library/benchmarks/offline_triple_order_patterns.cpp
- /library/benchmarks/offline_triple_order_patterns.cpp.html
title: benchmarks/offline_triple_order_patterns.cpp
---
