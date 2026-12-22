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
    #include <chrono>\n#include <cstdlib>\n#include <iostream>\n#include <random>\n\
    #include <tuple>\nusing namespace std;\nusing S=eez::fast::OfflineRectangleOrderStatistics;\n\
    using I=S::I64;using W=S::Wide;\nusing P=S::Point;using Q=S::Query;using A=S::Result;\n\
    struct Kd {\n struct Node { I lx,rx,ly,ry;int l,r,a=-1,b=-1; };\n vector<Node>\
    \ t;vector<P> p;\n explicit Kd(const vector<P>&a):p(a){\n   auto go=[&](auto&&self,int\
    \ l,int r,int d)->int{\n      if(l==r)return -1;\n      Node o{p[l].x,p[l].x,p[l].y,p[l].y,l,r};int\
    \ id=t.size();t.push_back(o);\n      for(int i=l+1;i<r;i++){o.lx=min(o.lx,p[i].x);o.rx=max(o.rx,p[i].x);o.ly=min(o.ly,p[i].y);o.ry=max(o.ry,p[i].y);}\n\
    \      if(r-l>16){\n        int m=(l+r)/2;\n        nth_element(p.begin()+l,p.begin()+m,p.begin()+r,[&](P\
    \ a,P b){return (d%2)?a.y<b.y:a.x<b.x;});\n        o.a=self(self,l,m,d+1);o.b=self(self,m,r,d+1);\n\
    \      }\n      t[id]=o;return id;\n   };go(go,0,p.size(),0);\n }\n void report(Q\
    \ q,vector<pair<I,I>>& out)const{\n   if(t.empty()||q.l>=q.r||q.b>=q.t)return;\n\
    \   auto go=[&](auto&&self,int id)->void{\n      const auto n=t[id];\n      if(n.rx<q.l||n.lx>=q.r||n.ry<q.b||n.ly>=q.t)return;\n\
    \      if(q.l<=n.lx&&n.rx<q.r&&q.b<=n.ly&&n.ry<q.t){\n        for(int i=n.l;i<n.r;i++)if(p[i].multiplicity>0)out.emplace_back(p[i].score,p[i].multiplicity);\n\
    \      } else if(n.a!=-1){self(self,n.a);self(self,n.b);}\n      else for(int\
    \ i=n.l;i<n.r;i++){auto a=p[i];if(q.l<=a.x&&a.x<q.r&&q.b<=a.y&&a.y<q.t&&a.multiplicity>0)out.emplace_back(a.score,a.multiplicity);}\n\
    \   };go(go,0);\n }\n};\noptional<A> select(vector<pair<I,I>>&p,I k){\n if(k<=0)return\
    \ {};\n I all=0;for(auto [v,m]:p)all+=m;if(k>all)return {};\n // Select by record\
    \ median, accumulate multiplicities to pick side. Ensure\n // geometrically shrinking\
    \ record count independently of multiplicity.\n int l=0,r=p.size();W sum=0;\n\
    \ while(l<r){\n    int mid=(l+r)/2;\n    nth_element(p.begin()+l,p.begin()+mid,p.begin()+r,[](auto\
    \ a,auto b){return a.first<b.first;});\n    I v=p[mid].first,left=0,same=0;W sm=0;\n\
    \    auto a=partition(p.begin()+l,p.begin()+r,[&](auto x){return x.first<v;});\n\
    \    auto b=partition(a,p.begin()+r,[&](auto x){return x.first==v;});\n    for(auto\
    \ i=p.begin()+l;i<a;i++){left+=i->second;sm+=W(i->first)*i->second;}\n    for(auto\
    \ i=a;i<b;i++)same+=i->second;\n    if(k<=left)r=a-p.begin();\n    else if(k<=left+same)return\
    \ A{v,sum+sm+W(k-left)*v};\n    else {l=b-p.begin();k-=left+same;sum+=sm+W(same)*v;}\n\
    \ }\n std::abort();\n}\nvector<optional<A>> kd_batch(const vector<P>&p,const vector<Q>&q){\n\
    \ Kd tree(p);vector<pair<I,I>>z;vector<optional<A>>a;\n for(auto x:q){z.clear();tree.report(x,z);a.push_back(select(z,x.k));}\n\
    \ return a;\n}\nint main(){\n    std::mt19937_64 rng(898259341);\n    for(auto\
    \ [n,q,mode]:std::vector<std::tuple<int,int,int>>{\n          {12000,2800,0},{20000,1800,1},{16000,5000,2},\n\
    \          {16000,16,3},{20000,2800,4},{20000,1800,5},{20000,1800,6}\n    }){\n\
    \        std::vector<P> pts;std::vector<Q> qs;\n        for(int i=0;i<n;++i)pts.push_back({I(rng()%32768),I(rng()%32768),I(rng()%(mode==4?8:100000))-500,I(rng()%5)+1});\n\
    \        if(mode==6)for(auto& p:pts)p.y=p.x+I(rng()%21)-10;\n        for(int i=0;i<q;++i){\n\
    \            int l=rng()%32768,b=rng()%32768;\n            int wx=mode==1?500:mode==2?3500:mode==6?4500:18000;\n\
    \            int wy=mode==5?40:wx;\n            if(mode==6){l=rng()%21000;b=l+6300;}\n\
    \            qs.push_back({l,l+wx,b,b+wy,1+I(rng()%(mode==1?5:mode==2?160:mode==5?24:10000))});\n\
    \        }\n        std::vector<double> times[2];std::vector<std::optional<A>>\
    \ expected;\n        for(int p=0;p<5;++p)for(int j=0;j<2;++j){\n            int\
    \ route=(p+j)%2;\n            auto s=std::chrono::steady_clock::now();\n     \
    \       auto z=route?S::solve(pts,qs):kd_batch(pts,qs);\n            times[route].push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-s).count());\n\
    \            if(expected.empty())expected=std::move(z);else if(expected!=z)std::abort();\n\
    \        }\n        for(auto& v:times)std::sort(v.begin(),v.end());\n        std::cout<<\"\
    N=\"<<n<<\" Q=\"<<q<<\" mode=\"<<mode<<\" KD=\"<<times[0][2]<<\" ms auto=\"<<times[1][2]<<\"\
    \ ms\"<<std::endl;\n    }\n}\n"
  dependsOn:
  - fast/data-structure/OfflineRectangleOrderStatistics.hpp
  isVerificationFile: false
  path: benchmarks/offline_rectangle_order_statistics.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:08:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/offline_rectangle_order_statistics.cpp
layout: document
redirect_from:
- /library/benchmarks/offline_rectangle_order_statistics.cpp
- /library/benchmarks/offline_rectangle_order_statistics.cpp.html
title: benchmarks/offline_rectangle_order_statistics.cpp
---
