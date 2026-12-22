---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RangeExtremumIndex.hpp
    title: "\u9759\u7684\u306A\u533A\u9593\u306E\u6700\u5C0F\u30FB\u6700\u5927\u4F4D\
      \u7F6E"
  - icon: ':warning:'
    path: fast/data-structure/OfflineRectangleOrderStatistics.hpp
    title: "\u9577\u65B9\u5F62\u5185\u306E k \u756A\u76EE\u306E\u5024\u3068\u5C0F\u3055\
      \u3044\u65B9\u304B\u3089 k \u500B\u306E\u548C\uFF08\u30AA\u30D5\u30E9\u30A4\u30F3\
      \uFF09"
  - icon: ':warning:'
    path: fast/data-structure/RectangleTopKIndex.hpp
    title: "\u9577\u65B9\u5F62\u5185\u306E\u4E0A\u4F4D K \u70B9\u3092\u91CD\u307F\u9806\
      \u306B\u5217\u6319"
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
  code: "#include \"../fast/data-structure/RectangleTopKIndex.hpp\"\n#include \"../fast/data-structure/OfflineRectangleOrderStatistics.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <chrono>\n\
    #include <cstddef>\n#include <cstdint>\n#include <iostream>\n#include <numeric>\n\
    #include <random>\n#include <tuple>\n#include <utility>\n#include <vector>\nusing\
    \ S=eez::fast::RectangleTopKIndex;\nusing Off=eez::fast::OfflineRectangleOrderStatistics;\n\
    using I=S::I;\nusing P=S::Point;\nusing C=std::chrono::steady_clock;\nstruct Q\
    \ {S::Box box;std::size_t k;};\nusing Output=std::vector<std::vector<S::Hit>>;\n\
    \nstatic bool before(const std::vector<P>& p,int a,int b){\n    if(p[a].weight!=p[b].weight)return\
    \ p[a].weight>p[b].weight;\n    return a<b;\n}\nstatic Output scan(const std::vector<P>&\
    \ p,const std::vector<Q>& queries){\n    std::vector<int> a(p.size()),b;\n   \
    \ std::iota(a.begin(),a.end(),0);b=a;\n    std::sort(a.begin(),a.end(),[&](int\
    \ i,int j){return p[i].x<p[j].x;});\n    std::sort(b.begin(),b.end(),[&](int i,int\
    \ j){return p[i].y<p[j].y;});\n    Output out;\n    out.reserve(queries.size());\n\
    \    std::vector<int> found;\n    for(auto q:queries){\n        const auto [x0,x1,y0,y1]=q.box;\n\
    \        auto xl=std::lower_bound(a.begin(),a.end(),x0,[&](int i,I x){return p[i].x<x;});\n\
    \        auto xr=std::upper_bound(a.begin(),a.end(),x1,[&](I x,int i){return x<p[i].x;});\n\
    \        auto yl=std::lower_bound(b.begin(),b.end(),y0,[&](int i,I y){return p[i].y<y;});\n\
    \        auto yr=std::upper_bound(b.begin(),b.end(),y1,[&](I y,int i){return y<p[i].y;});\n\
    \        found.clear();\n        int winner=-1;\n        const auto consider=[&](int\
    \ i){\n            if(q.k==1){\n                if(winner<0||before(p,i,winner))winner=i;\n\
    \            }else found.push_back(i);\n        };\n        if(xr-xl<yr-yl){\n\
    \            for(;xl!=xr;++xl)if(y0<=p[*xl].y&&p[*xl].y<=y1)consider(*xl);\n \
    \       }else{\n            for(;yl!=yr;++yl)if(x0<=p[*yl].x&&p[*yl].x<=x1)consider(*yl);\n\
    \        }\n        if(q.k==1){\n            auto& dst=out.emplace_back();\n \
    \           if(winner>=0)dst.push_back({winner,p[winner]});\n            continue;\n\
    \        }\n        const auto less=[&](int a,int b){return before(p,a,b);};\n\
    \        if(found.size()>q.k){\n            std::nth_element(found.begin(),found.begin()+q.k,found.end(),less);\n\
    \            found.resize(q.k);\n        }\n        std::sort(found.begin(),found.end(),less);\n\
    \        auto& dst=out.emplace_back();\n        dst.reserve(found.size());\n \
    \       for(int i:found)dst.push_back({i,p[i]});\n    }\n    return out;\n}\n\
    static Output offline(const std::vector<P>& p,const std::vector<Q>& queries){\n\
    \    std::vector<int> order(p.size());\n    std::iota(order.begin(),order.end(),0);\n\
    \    std::sort(order.begin(),order.end(),[&](int a,int b){return before(p,a,b);});\n\
    \    std::vector<Off::Point> pts(p.size());\n    for(std::size_t j=0;j<order.size();++j){\n\
    \        int i=order[j];pts[i]={p[i].x,p[i].y,I(j),1};\n    }\n    std::vector<Off::Query>\
    \ qs;\n    for(auto q:queries)for(std::size_t k=1;k<=q.k;k++)\n        qs.push_back({q.box.xl,q.box.xr+1,q.box.yl,q.box.yr+1,I(k)});\n\
    \    auto got=Off::solve(pts,qs);\n    Output out;\n    out.reserve(queries.size());\n\
    \    std::size_t i=0;\n    for(auto q:queries){\n        auto& v=out.emplace_back();\n\
    \        for(std::size_t k=0;k<q.k;k++,i++)if(got[i]){\n            int j=order[got[i]->kth];\n\
    \            v.push_back({j,p[j]});\n        }\n    }\n    return out;\n}\nstatic\
    \ Output online(const std::vector<P>& p,const std::vector<Q>& queries){\n    const\
    \ S index(p);\n    Output out;\n    out.reserve(queries.size());\n    for(auto\
    \ q:queries){\n        if(q.k==1){\n            auto z=index.best(q.box);\n  \
    \          auto& v=out.emplace_back();\n            if(z)v.push_back(*z);\n  \
    \      }else out.push_back(index.top_k(q.box,q.k));\n    }\n    return out;\n\
    }\n\nint main(){\n    std::mt19937_64 rng(7716387);\n    for(auto[n,q,k,mode]:{std::tuple{65000,7800,1,0},{48000,4200,8,1},\n\
    \                            {65000,18000,5,2},{36000,6,3,3},{15000,800,256,4}}){\n\
    \        std::vector<P> points;\n        for(int i=0;i<n;i++)\n            points.push_back({I(rng()%200001)-100000,I(rng()%200001)-100000,I(rng()%2001)-1000});\n\
    \        std::vector<Q> queries;\n        for(int i=0;i<q;i++){\n            const\
    \ I x=I(rng()%100000)-90000,y=I(rng()%100000)-90000;\n            const I dx=mode==2?31:80000+I(rng()%9000);\n\
    \            const I dy=mode==2?31:80000+I(rng()%9000);\n            queries.push_back({{x,x+dx,y,y+dy},std::size_t(k)});\n\
    \        }\n        const auto expected=scan(points,queries);\n        const int\
    \ methods=mode==4?2:3;\n        std::array<std::vector<double>,3> times;\n   \
    \     for(int run=0;run<5;run++)for(int j=0;j<methods;j++){\n            const\
    \ int m=(run+j)%methods;\n            const auto start=C::now();\n           \
    \ auto got=m==0?scan(points,queries):m==1?online(points,queries):offline(points,queries);\n\
    \            const auto finish=C::now();\n            assert(got==expected);\n\
    \            times[m].push_back(std::chrono::duration<double,std::milli>(finish-start).count());\n\
    \        }\n        for(auto& a:times)std::sort(a.begin(),a.end());\n        std::cout<<\"\
    mode=\"<<mode<<\" n=\"<<n<<\" q=\"<<q<<\" k=\"<<k<<\" scan/index/offline \"\n\
    \                 <<times[0][2]<<\"/\"<<times[1][2]<<\"/\";\n        if(methods==3)std::cout<<times[2][2];else\
    \ std::cout<<\"n/a\";\n        std::cout<<\"ms\\n\"<<std::flush;\n    }\n}\n"
  dependsOn:
  - fast/data-structure/RectangleTopKIndex.hpp
  - daily/data-structure/RangeExtremumIndex.hpp
  - fast/data-structure/OfflineRectangleOrderStatistics.hpp
  isVerificationFile: false
  path: benchmarks/rectangle_top_k_index.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:47:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/rectangle_top_k_index.cpp
layout: document
redirect_from:
- /library/benchmarks/rectangle_top_k_index.cpp
- /library/benchmarks/rectangle_top_k_index.cpp.html
title: benchmarks/rectangle_top_k_index.cpp
---
