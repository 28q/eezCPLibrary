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
    \ <bit>\n#include <cassert>\n#include <iostream>\n#include <map>\nusing S=eez::fast::OrthogonalRectanglePartition;\n\
    using I=S::I64;using P=S::Point;using Poly=std::vector<P>;\nstatic Poly boundary(int\
    \ mask,int w,int h) {\n    std::map<P,P> next;\n    auto cell=[&](int x,int y){return\
    \ x>=0 && x<w && y>=0 && y<h && ((mask>>(x+w*y))&1);};\n    for(int y=0;y<h;++y)for(int\
    \ x=0;x<w;++x)if(cell(x,y)){\n        if(!cell(x,y-1) && !next.emplace(P{x,y},P{x+1,y}).second)return\
    \ {};\n        if(!cell(x+1,y) && !next.emplace(P{x+1,y},P{x+1,y+1}).second)return\
    \ {};\n        if(!cell(x,y+1) && !next.emplace(P{x+1,y+1},P{x,y+1}).second)return\
    \ {};\n        if(!cell(x-1,y) && !next.emplace(P{x,y+1},P{x,y}).second)return\
    \ {};\n    }\n    if(next.empty())return {};\n    const P first=next.begin()->first;P\
    \ here=first;std::size_t n=next.size();Poly out;\n    do{\n        auto i=next.find(here);if(i==next.end())return\
    \ {};\n        out.push_back(here);here=i->second;next.erase(i);\n    }while(!(here==first));\n\
    \    return out.size()==n?out:Poly{};\n}\nstatic int covered(const std::vector<S::Rectangle>&\
    \ result,const std::vector<I>& xs,\n                     const std::vector<I>&\
    \ ys,int w,int h){\n    auto find=[](const std::vector<I>& axis,I v){\n      \
    \  auto it=std::lower_bound(axis.begin(),axis.end(),v);\n        assert(it!=axis.end()\
    \ && *it==v);\n        return int(it-axis.begin());\n    };\n    int mask=0;\n\
    \    for(auto rec:result){\n        int l=find(xs,rec.l),r=find(xs,rec.r),b=find(ys,rec.b),t=find(ys,rec.t);\n\
    \        assert(0<=l && l<r && r<=w && 0<=b && b<t && t<=h);\n        for(int\
    \ y=b;y<t;++y)for(int x=l;x<r;++x){\n            const int k=1<<(x+w*y);assert(!(mask&k));mask|=k;\n\
    \        }\n    }\n    return mask;\n}\nint main(){\n    constexpr int w=4,h=4,A=w*h;\n\
    \    std::array<std::vector<int>,A> containing;\n    for(int l=0;l<w;++l)for(int\
    \ r=l+1;r<=w;++r)\n    for(int b=0;b<h;++b)for(int t=b+1;t<=h;++t){\n        int\
    \ mask=0;\n        for(int y=b;y<t;++y)for(int x=l;x<r;++x)mask|=1<<(x+w*y);\n\
    \        for(int i=0;i<A;++i)if(mask>>i&1)containing[i].push_back(mask);\n   \
    \ }\n    std::vector<int> optimum(1<<A);int checked=0;\n    for(int m=1;m<(1<<A);++m){\n\
    \        int i=std::countr_zero(unsigned(m)),want=A;\n        for(int part:containing[i])if((part&m)==part)want=std::min(want,1+optimum[m^part]);\n\
    \        optimum[m]=want;\n        Poly p=boundary(m,w,h);if(p.empty())continue;\n\
    \        if(m%2)std::reverse(p.begin(),p.end());\n        if(m%3==0)std::rotate(p.begin(),p.begin()+m%p.size(),p.end());\n\
    \        std::vector<I> x{0,1,2,3,4},y=x;\n        if(m%11==0){\n            x={INT64_MIN,-1000,-3,12,INT64_MAX};y={INT64_MIN,-12,3,1000,INT64_MAX};\n\
    \            for(auto& u:p){u.x=x[u.x];u.y=y[u.y];}\n        }\n        S::Options\
    \ opt;\n        if(m%7==0){opt.max_direct_ray_pairs=0;opt.matching.max_explicit_edges=0;}\n\
    \        auto rects=S::solve(p,opt);\n        assert(int(rects.size())==want &&\
    \ covered(rects,x,y,w,h)==m);++checked;\n    }\n    assert(checked==9349);\n \
    \   const I lo=INT64_MIN,hi=INT64_MAX;\n    auto r=S::solve(Poly{ {lo,lo},{0,lo},{hi,lo},{hi,hi},{lo,hi},{lo,0}\
    \ });\n    assert(r==std::vector<S::Rectangle>({ {lo,lo,hi,hi} }));\n    for(const\
    \ Poly& p:std::vector<Poly>{\n        {},\n        {{0,0},{5,0},{5,5},{0,5},{0,0}},\
    \ // explicit repeated closing point\n        {{0,0},{1,0},{3,0},{2,0},{2,3},{0,3}},\
    \ // backtracking on a side\n        {{0,0},{5,0},{5,4},{2,4},{2,-2},{7,-2},{7,6},{0,6}},\
    \ // transversal self-intersection\n        {{0,0},{2,0},{2,2},{0,2},{0,0},{-2,0},{-2,-2},{0,-2}},\
    \ // self-touch\n        {{0,0},{3,0},{2,2},{0,2}}\n    }){\n        bool bad=false;try{(void)S::solve(p);}catch(const\
    \ std::invalid_argument&){bad=true;}\n        assert(bad);\n    }\n    std::cout<<checked<<\"\
    \ exact optimal grid partitions and covers, full i64 remaps and invalid topology\
    \ controls passed\\n\";\n}\n"
  dependsOn:
  - fast/geometry/OrthogonalRectanglePartition.hpp
  - fast/geometry/OrthogonalSegmentMatching.hpp
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: tests/orthogonal_rectangle_partition.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:43:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/orthogonal_rectangle_partition.cpp
layout: document
redirect_from:
- /library/tests/orthogonal_rectangle_partition.cpp
- /library/tests/orthogonal_rectangle_partition.cpp.html
title: tests/orthogonal_rectangle_partition.cpp
---
