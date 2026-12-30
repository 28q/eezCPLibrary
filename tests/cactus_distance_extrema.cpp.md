---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BlockCutForest.hpp
    title: "\u4E8C\u91CD\u9023\u7D50\u6210\u5206\u30FB\u95A2\u7BC0\u70B9\u30FB1\u9802\
      \u70B9\u524A\u9664\u5F8C\u306E\u9023\u7D50\u6027"
  - icon: ':warning:'
    path: fast/graph/CactusDistanceExtrema.hpp
    title: "\u30AB\u30AF\u30BF\u30B9\u68EE\u306E\u5168\u9802\u70B9\u304B\u3089\u306E\
      \u8DDD\u96E2\uFF0B\u9802\u70B9\u91CD\u307F\u306E\u6700\u5C0F\u5024\u30FB\u6700\
      \u5927\u5024"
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
    \ fast/graph/CactusDistanceExtrema.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../fast/graph/CactusDistanceExtrema.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <numeric>\n#include <random>\nusing S=eez::fast::CactusDistanceExtrema;\n\
    using W=S::Wide;using Edge=S::Edge;using Prize=S::Prize;\nusing E=std::vector<Edge>;using\
    \ P=std::vector<Prize>;\nusing R=std::vector<S::Result>;\nusing Obj=S::Objective;\n\
    static bool prefer(const S::Result& a,const S::Result& b,bool far){\n    if(!b)return\
    \ true;\n    if(a.score==b.score)return a.vertex<b.vertex;\n    return far?a.score>b.score:a.score<b.score;\n\
    }\nstatic void check(int n,const E& es,const P& rewards){\n    const W inf=W(1)<<120;\n\
    \    std::vector<std::vector<W>> d(n,std::vector<W>(n,inf));\n    for(int i=0;i<n;++i)d[i][i]=0;\n\
    \    for(auto e:es)d[e.u][e.v]=d[e.v][e.u]=std::min(d[e.u][e.v],W(e.length));\n\
    \    for(int i=0;i<n;++i)for(int u=0;u<n;++u)for(int v=0;v<n;++v)\n        d[u][v]=std::min(d[u][v],d[u][i]+d[i][v]);\n\
    \    const S index(n,es);\n    for(bool far:{false,true})for(bool exclude:{false,true}){\n\
    \        R a(n),b(n);\n        for(int u=0;u<n;++u)for(int v=0;v<n;++v){\n   \
    \         if(d[u][v]==inf || (exclude && u==v))continue;\n            S::Result\
    \ simple{d[u][v],v};\n            if(prefer(simple,b[u],far))b[u]=simple;\n  \
    \          if(rewards[v]){\n                S::Result weighted{d[u][v]+*rewards[v],v};\n\
    \                if(prefer(weighted,a[u],far))a[u]=weighted;\n            }\n\
    \        }\n        const Obj mode=far?Obj::maximum:Obj::minimum;\n        assert(index.solve(rewards,mode,exclude)==a);\n\
    \        assert(index.solve(mode,exclude)==b);\n    }\n}\nint main(){\n    std::mt19937_64\
    \ gen(12828104);\n    long long total=0;\n    for(int t=0;t<1700;++t){\n     \
    \   int n=gen()%57;\n        P p(n);E ans;\n        std::vector<int> id(n);std::iota(id.begin(),id.end(),0);std::shuffle(id.begin(),id.end(),gen);\n\
    \        for(auto& x:p)if(gen()%5)x=t%5==0 && gen()%2?INT64_MIN:t%7==0 && gen()%2?INT64_MAX:\n\
    \                                    std::int64_t(gen()%59)-30;\n        auto\
    \ w=[&]()->std::uint64_t{return t%3==0?0:t%4==0 && gen()%2?UINT64_MAX-gen()%64:gen()%12;};\n\
    \        for(int i=1;i<n;){\n            if(gen()%5==0){++i;continue;}\n     \
    \       int root=gen()%i,k=1+gen()%std::min(15,n-i),prev=root;\n            if(gen()%4==0){ans.push_back({id[root],id[i],w()});++i;}\n\
    \            else{\n                for(int j=0;j<k;++j){ans.push_back({id[prev],id[i+j],w()});prev=i+j;}\n\
    \                ans.push_back({id[root],id[prev],w()});i+=k;\n            }\n\
    \        }\n        std::shuffle(ans.begin(),ans.end(),gen);\n        check(n,ans,p);total+=8*n;\n\
    \    }\n    check(3,E{ {0,1,UINT64_MAX},{0,1,UINT64_MAX-2} },P{INT64_MIN,INT64_MAX,std::nullopt});\n\
    \    check(1,{},P{INT64_MIN});\n    {\n        const int n=80000;E es;es.reserve(n);\n\
    \        for(int i=0;i<n;++i)es.push_back({i,(i+1)%n,0});\n        P p(n);p[432]=7;p[21563]=7;\n\
    \        const S index(n,es);\n        auto v=index.solve(p,Obj::maximum,true);\n\
    \        for(int i=0;i<n;++i)assert(v[i].score==7 && v[i].vertex==(i==432?21563:432));\n\
    \        v=index.solve(Obj::minimum,true);\n        for(int i=0;i<n;++i)assert(v[i].score==0\
    \ && v[i].vertex==(i==0?1:0));\n        std::fill(p.begin(),p.end(),std::nullopt);\n\
    \        v=index.solve(p,Obj::maximum,true);\n        for(auto z:v)assert(!z);\n\
    \    }\n    for(auto es:{E{ {0,1,2},{0,1,3},{0,1,4} },\n                 E{ {0,1,1},{0,2,1},{2,1,1},{0,3,1},{3,1,1}\
    \ },E{ {0,0,0} }}){\n        bool bad=false;try{(void)S(4,es);}catch(const std::invalid_argument&){bad=true;}\n\
    \        assert(bad);\n    }\n    bool bad=false;try{(void)S(2,E{ {0,2,0} });}catch(const\
    \ std::out_of_range&){bad=true;}\n    assert(bad);bad=false;\n    try{(void)S(1,{}).solve(P{},Obj::minimum);}catch(const\
    \ std::invalid_argument&){bad=true;}\n    assert(bad);\n    std::cout<<total<<\"\
    \ Floyd distance/target answers for both prize modes and self rules passed, plus\
    \ zero-cycle and guard controls\\n\";\n}\n"
  dependsOn:
  - fast/graph/CactusDistanceExtrema.hpp
  - daily/graph/BlockCutForest.hpp
  isVerificationFile: false
  path: tests/cactus_distance_extrema.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:18:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/cactus_distance_extrema.cpp
layout: document
redirect_from:
- /library/tests/cactus_distance_extrema.cpp
- /library/tests/cactus_distance_extrema.cpp.html
title: tests/cactus_distance_extrema.cpp
---
