---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  - icon: ':warning:'
    path: fast/geometry/OrthogonalRectanglePartition.hpp
    title: "\u7A74\u306E\u306A\u3044\u76F4\u4EA4\u591A\u89D2\u5F62\u306E\u6700\u5C0F\
      \u9577\u65B9\u5F62\u5206\u5272"
  - icon: ':warning:'
    path: fast/geometry/OrthogonalSegmentMatching.hpp
    title: "\u6C34\u5E73\u30FB\u5782\u76F4\u7DDA\u5206\u306E\u4EA4\u5DEE\u30B0\u30E9\
      \u30D5\u306E\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0"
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
    \ fast/geometry/OrthogonalRectanglePartition.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../fast/geometry/OrthogonalRectanglePartition.hpp\"\n#include\
    \ <chrono>\n#include <cstdlib>\n#include <iostream>\nusing S=eez::fast::OrthogonalRectanglePartition;\n\
    using P=S::Point;\nusing std::vector;\nvector<P> comb(int n,bool both,bool four){\n\
    \ const int w=3*n+8;vector<P>p{{0,0}};\n auto bottom=[&](int i,int dept){int a=3*i+4,b=a+1;p.emplace_back(a,0);p.emplace_back(a,dept);p.emplace_back(b,dept);p.emplace_back(b,0);};\n\
    \ auto right=[&](int i,int dept){int a=3*i+4,b=a+1;p.emplace_back(w,a);p.emplace_back(w-dept,a);p.emplace_back(w-dept,b);p.emplace_back(w,b);};\n\
    \ auto top=[&](int i,int dept){int a=3*i+4,b=a+1;p.emplace_back(b,w);p.emplace_back(b,w-dept);p.emplace_back(a,w-dept);p.emplace_back(a,w);};\n\
    \ auto left=[&](int i,int dept){int a=3*i+4,b=a+1;p.emplace_back(0,b);p.emplace_back(dept,b);p.emplace_back(dept,a);p.emplace_back(0,a);};\n\
    \ if(four)for(int i=0;i<n;i++)bottom(i,1+(i%3));\n p.emplace_back(w,0);\n if(both)for(int\
    \ i=0;i<n;i++)right(i,2);\n p.emplace_back(w,w);\n if(four)for(int i=n;i-->0;)top(i,1+(i%3));\n\
    \ p.emplace_back(0,w);\n for(int i=n;i-->0;)left(i,2);\n return p;\n}\nint main(){\n\
    \    for(auto [n,mode]:std::vector<std::pair<int,int>>{{50,0},{1000,0},{1500,1},{800,2}}){\n\
    \        auto p=comb(n,mode>=1,mode>=2);\n        auto want=S::solve(p).size();\n\
    \        std::vector<double> t[3];int routes=mode==0 && n==50?3:2;\n        S::Options\
    \ naive;naive.max_direct_ray_pairs=UINT64_MAX;\n        naive.matching.max_explicit_edges=std::numeric_limits<int>::max()-1;\n\
    \        S::Options force;force.max_direct_ray_pairs=0;force.matching.max_explicit_edges=0;\n\
    \        for(int r=0;r<5;++r)for(int j=0;j<routes;++j){\n            int path=(r+j)%routes;\n\
    \            auto begin=std::chrono::steady_clock::now();\n            auto rect=S::solve(p,path==0?naive:path==1?S::Options{}:force);\n\
    \            t[path].push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-begin).count());\n\
    \            if(rect.size()!=want)std::abort();\n        }\n        for(auto&\
    \ a:t)std::sort(a.begin(),a.end());\n        std::cout<<\"N \"<<p.size()<<\" mode\
    \ \"<<mode<<\" rectangles \"<<want\n            <<\" direct+explicit \"<<t[0][2]<<\"\
    \ ms automatic \"<<t[1][2]<<\" ms\";\n        if(routes==3)std::cout<<\" forced\
    \ sweep+implicit \"<<t[2][2]<<\" ms\";\n        std::cout<<std::endl;\n    }\n\
    }\n"
  dependsOn:
  - fast/geometry/OrthogonalRectanglePartition.hpp
  - fast/geometry/OrthogonalSegmentMatching.hpp
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: benchmarks/orthogonal_rectangle_partition.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:43:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/orthogonal_rectangle_partition.cpp
layout: document
redirect_from:
- /library/benchmarks/orthogonal_rectangle_partition.cpp
- /library/benchmarks/orthogonal_rectangle_partition.cpp.html
title: benchmarks/orthogonal_rectangle_partition.cpp
---
