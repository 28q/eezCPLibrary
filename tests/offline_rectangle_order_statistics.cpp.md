---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/data-structure/OfflineRectangleOrderStatistics.hpp
    title: "\u9577\u65B9\u5F62\u5185\u306E k \u756A\u76EE\u306E\u5024\u3068\u5C0F\u3055\
      \u3044\u65B9\u304B\u3089 k \u500B\u306E\u548C\uFF08\u30AA\u30D5\u30E9\u30A4\u30F3\
      \uFF09"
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
    \ fast/data-structure/OfflineRectangleOrderStatistics.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "#include \"../fast/data-structure/OfflineRectangleOrderStatistics.hpp\"\n\
    #include <cassert>\n#include <iostream>\n#include <random>\nusing S=eez::fast::OfflineRectangleOrderStatistics;\n\
    using I=S::I64;using W=S::Wide;\nusing Ps=std::vector<S::Point>;using Qs=std::vector<S::Query>;\n\
    using Rs=std::vector<std::optional<S::Result>>;\nstatic Rs direct_sort(const Ps&\
    \ p,const Qs& qs){\n    Rs o;\n    for(auto q:qs){\n        std::vector<std::pair<I,I>>\
    \ a;\n        if(q.k>0)for(auto x:p)\n            if(x.multiplicity>0 && q.l<=x.x\
    \ && x.x<q.r && q.b<=x.y && x.y<q.t)\n                a.emplace_back(x.score,x.multiplicity);\n\
    \        std::sort(a.begin(),a.end());\n        W score=0;I left=q.k;\n      \
    \  std::optional<S::Result> r;\n        for(auto [v,m]:a){\n            if(m>=left){r=S::Result{v,score+W(v)*left};break;}\n\
    \            score+=W(v)*m;left-=m;\n        }\n        o.push_back(r);\n    }\n\
    \    return o;\n}\nstatic void check(const Ps& p,const Qs& q){\n    assert(S::solve(p,q)==direct_sort(p,q));\n\
    }\nint main(){\n    std::mt19937_64 gen(358717);\n    int calls=0;\n    for(int\
    \ t=0;t<3000;++t){\n        Ps p(gen()%46);Qs q(gen()%55);\n        auto coordinate=[&]()->I{\n\
    \            if(t%7==0 && gen()%4==0)return gen()%2?INT64_MIN:INT64_MAX;\n   \
    \         return I(gen()%39)-18;\n        };\n        for(auto& z:p)z={coordinate(),coordinate(),coordinate(),I(gen()%61)};\n\
    \        for(auto& a:q){\n            a={coordinate(),coordinate(),coordinate(),coordinate(),I(gen()%3200)-6};\n\
    \            if(t%3){if(a.l>a.r)std::swap(a.l,a.r);if(a.b>a.t)std::swap(a.b,a.t);}\n\
    \        }\n        calls+=q.size();check(p,q);\n    }\n    for(int t=0;t<130;++t){\n\
    \        Ps p(650+gen()%1550);Qs q(61+gen()%100);\n        int d=t%3==0?4:955;\n\
    \        for(auto& z:p)\n            z={I(gen()%1500)-750,I(gen()%1500)-750,I(gen()%d)-d/2,1+I(gen()%13)};\n\
    \        if(t%4==0){p[0]={INT64_MIN,INT64_MIN,INT64_MIN,1};\n            p[1]={INT64_MAX-1,INT64_MAX-1,INT64_MAX,2};}\n\
    \        for(int i=0;i<int(q.size());++i){\n            I l=I(gen()%1500)-750,b=I(gen()%1500)-750,lw=1+I(gen()%2149),bw=1+I(gen()%2149);\n\
    \            if(i%7==0)q[i]={INT64_MIN,INT64_MAX,INT64_MIN,INT64_MAX,I(gen()%28000)};\n\
    \            else q[i]={l,l+lw,b,b+bw,1+I(gen()%9000)};\n        }\n        calls+=q.size();check(p,q);\n\
    \    }\n    {\n        const I M=INT64_MAX, L=INT64_MIN;\n        Ps p(1113);\n\
    \        for(int i=0;i<int(p.size());++i)p[i]={i-556,i-556,i%2?M:L,1};\n     \
    \   p[0].multiplicity=M-1113+1;\n        Qs q(30);\n        for(int i=0;i<int(q.size());++i)q[i]={L,M,L,M,i%3==0?M:i%3==1?M-900:1};\n\
    \        q.push_back({-500,M,L,M,M});q.push_back({L,M,-510,M,12});\n        check(p,q);\n\
    \        auto z=S::solve(p,q);assert(z[0] && z[0]->sum<W(0) && z[0]->kth==M);\n\
    \        p[0].score=M;p[1].score=L;\n        check(p,q);\n        z=S::solve(p,q);assert(z[0]\
    \ && z[0]->sum>W(0));\n        // Both x cuts inside point range, with a heavy\
    \ negative prefix before l.\n        p[0].score=L;p[0].x=L;p[0].y=0;\n       \
    \ q.resize(30);\n        for(int i=0;i<int(q.size());++i)q[i]={-50,555,-500,501,1000+i};\n\
    \        check(p,q);\n    }\n    {\n        Ps p(2100);Qs q;\n        for(int\
    \ i=0;i<int(p.size());++i)p[i]={i,i/11,i%9-4,1+i%5};\n        for(int j=0;j<49;++j){\n\
    \            q.push_back({0,2100,j,j+2,16}); // y-selective; x covers every point\n\
    \            q.push_back({10*j,10*j+8,0,2100,10}); // x-selective\n          \
    \  q.push_back({0,2100,0,2100,678+j}); // batched alongside both\n        }\n\
    \        check(p,q);calls+=q.size();\n    }\n    bool bad=false;\n    try{(void)S::solve(Ps{\
    \ {0,0,0,-1} },Qs{});}catch(const std::invalid_argument&){bad=true;}\n    assert(bad);bad=false;\n\
    \    try{(void)S::solve(Ps{ {0,0,0,INT64_MAX}, {1,1,0,1} },Qs{});}\n        catch(const\
    \ std::overflow_error&){bad=true;}\n    assert(bad);\n    std::cout<<calls<<\"\
    \ rectangle answers matched full sort, including batched branches and signed extrema\\\
    n\";\n}\n"
  dependsOn:
  - fast/data-structure/OfflineRectangleOrderStatistics.hpp
  isVerificationFile: false
  path: tests/offline_rectangle_order_statistics.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:08:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/offline_rectangle_order_statistics.cpp
layout: document
redirect_from:
- /library/tests/offline_rectangle_order_statistics.cpp
- /library/tests/offline_rectangle_order_statistics.cpp.html
title: tests/offline_rectangle_order_statistics.cpp
---
