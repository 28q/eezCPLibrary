---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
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
    \ fast/geometry/OrthogonalSegmentMatching.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"../fast/geometry/OrthogonalSegmentMatching.hpp\"\n#include <chrono>\n\
    #include <cstdlib>\n#include <iostream>\n#include <random>\nusing S=eez::fast::OrthogonalSegmentMatching;\n\
    using I=S::I64;using H=S::Horizontal;using V=S::Vertical;\nstatic std::vector<std::pair<int,int>>\
    \ report(const std::vector<H>& h,const std::vector<V>& v){\n    std::vector<std::tuple<I,int,int>>\
    \ events;\n    for(int i=0;i<int(h.size());++i){events.emplace_back(h[i].l,0,i);events.emplace_back(h[i].r,2,i);}\n\
    \    for(int j=0;j<int(v.size());++j)events.emplace_back(v[j].x,1,j);\n    std::sort(events.begin(),events.end());\n\
    \    std::set<std::pair<I,int>> active;\n    std::vector<std::pair<int,int>> edges;\n\
    \    for(auto [x,type,i]:events){\n        if(type==0)active.emplace(h[i].y,i);\n\
    \        else if(type==2)active.erase({h[i].y,i});\n        else for(auto it=active.lower_bound({v[i].b,-1});it!=active.end()\
    \ && it->first<=v[i].t;++it)\n            edges.emplace_back(it->second,i);\n\
    \    }\n    return edges;\n}\nint main(){\n    std::mt19937_64 gen(594318);\n\
    \    for(auto [n,mode]:std::vector<std::pair<int,int>>{{2500,0},{3600,1},{12000,2},{5000,3},{8000,4}}){\n\
    \        std::vector<H> h;std::vector<V> v;\n        for(int i=0;i<n;++i){\n \
    \           if(mode==4){h.push_back(i<n-1?H{i,i+1,0}:H{0,0,0});v.push_back({i,0,0});continue;}\n\
    \            I x=gen()%(2*n),y=gen()%(2*n),len=mode==0?3*n:mode==1?n+n/2:mode==2?20:250;\n\
    \            h.push_back({x,x+len,i});v.push_back({i,y-len/2,y+len/2});\n    \
    \    }\n        auto edges=report(h,v);\n        const int want=int(eez::daily::bipartite_matching(n,n,edges).edge_ids.size());\n\
    \        std::vector<double> elapsed[3];\n        for(int i=0;i<5;++i)for(int\
    \ j=0;j<3;++j){\n            int mode=(i+j)%3,r=0;\n            auto start=std::chrono::steady_clock::now();\n\
    \            if(mode==0){auto es=report(h,v);r=int(eez::daily::bipartite_matching(n,n,es).edge_ids.size());}\n\
    \            else if(mode==1){auto x=S::solve(h,v);r=x.size;if(x.horizontal_cover.size()+x.vertical_cover.size()!=std::size_t(r))std::abort();}\n\
    \            else{auto x=S::solve(h,v,{0,12000000});r=x.size;if(x.horizontal_cover.size()+x.vertical_cover.size()!=std::size_t(r))std::abort();}\n\
    \            elapsed[mode].push_back(std::chrono::duration<double,std::milli>(\n\
    \                std::chrono::steady_clock::now()-start).count());\n         \
    \   if(r!=want)std::abort();\n        }\n        for(auto& x:elapsed)std::sort(x.begin(),x.end());\n\
    \        std::cout<<\"N/side=\"<<n<<\" edges=\"<<edges.size()<<\" explicit=\"\
    <<elapsed[0][2]<<\" ms auto=\"<<elapsed[1][2]\n                 <<\" ms implicit=\"\
    <<elapsed[2][2]<<\" ms\"<<std::endl;\n    }\n}\n"
  dependsOn:
  - fast/geometry/OrthogonalSegmentMatching.hpp
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: benchmarks/orthogonal_segment_matching.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:29:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/orthogonal_segment_matching.cpp
layout: document
redirect_from:
- /library/benchmarks/orthogonal_segment_matching.cpp
- /library/benchmarks/orthogonal_segment_matching.cpp.html
title: benchmarks/orthogonal_segment_matching.cpp
---
