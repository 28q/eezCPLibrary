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
  code: "#include \"../fast/string/MinCostBackcopyParse.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\nusing S=eez::fast::MinCostBackcopyParse;using\
    \ I=S::I64;using W=S::Wide;\nusing V=std::vector<I>;using T=std::vector<S::Tier>;\n\
    static W all_edges(const V& a,const V& literal,const T& tiers){\n    int n=int(a.size());\
    \ W inf=W(1)<<120;std::vector<W> d(n+1,inf);d[0]=0;\n    for(int p=0;p<n;++p){\n\
    \        d[p+1]=std::min(d[p+1],d[p]+literal[p]);\n        for(const auto& t:tiers)\
    \ for(int src=0;src<p;++src){\n            int dist=p-src;\n            if(dist<t.min_distance\
    \ || dist>t.max_distance)continue;\n            W v=d[p]+t.base;\n           \
    \ for(int l=1;l<=std::min(t.max_length,n-p) && (t.allow_overlap || l<=dist);++l){\n\
    \                if(a[p+l-1]!=a[src+l-1])break;\n                v+=t.per_symbol;\n\
    \                if(l>=t.min_length)d[p+l]=std::min(d[p+l],v);\n            }\n\
    \        }\n    }\n    return d[n];\n}\nstatic W decode(const V& a,const V& w,const\
    \ T& tiers,const S::Result& r) {\n    V got; W paid=0;\n    for(auto step:r.tokens){\n\
    \        int p=int(got.size());\n        assert(step.start==p && step.length>=1\
    \ && (int)a.size()-p>=step.length);\n        if(step.tier==-1){\n            assert(step.source==-1\
    \ && step.length==1);\n            got.push_back(a[p]);paid+=w[p];\n        }\
    \ else {\n            assert(step.tier>=0 && step.tier<(int)tiers.size());\n \
    \           assert(step.source>=0 && step.source<p);\n            const auto t=tiers[step.tier];\n\
    \            int dist=p-step.source;\n            assert(t.min_distance<=dist\
    \ && dist<=t.max_distance);\n            assert(t.min_length<=step.length && step.length<=t.max_length);\n\
    \            assert(t.allow_overlap || step.length<=dist);\n            for(int\
    \ l=0;l<step.length;++l){\n                assert(step.source+l<(int)got.size());\n\
    \                int pos=step.source+l; I symbol=got[pos];got.push_back(symbol);\n\
    \            }\n            paid+=W(t.base)+W(t.per_symbol)*step.length;\n   \
    \     }\n    }\n    assert(got==a);return paid;\n}\nstatic void check(const V&\
    \ a,const V& w,const T& tiers) {\n    W want=all_edges(a,w,tiers);\n    auto r=S::solve(a,w,tiers);\n\
    \    assert(r.cost==want && decode(a,w,tiers,r)==want);\n    r=S::solve(a,w,tiers,{false,8'000'000});\n\
    \    assert(r.cost==want && r.tokens.empty());\n}\nint main(){\n    std::mt19937_64\
    \ rng(2026122207);\n    for(int n=0;n<=8;++n)for(int mask=0;mask<(1<<n);++mask){\n\
    \        V a(n),w(n);\n        for(int i=0;i<n;++i){a[i]=mask>>i&1;w[i]=i%5-2;}\n\
    \        for(bool overlap:{false,true}) {\n            check(a,w,{{ {1,99,1,99,-1,0,overlap},\
    \ {2,4,1,3,3,-2,true} }});\n            check(a,w,{{ {1,1,2,3,-5,1,overlap}, {1,2,1,4,0,-1,false}\
    \ }});\n        }\n    }\n    for(int rep=0;rep<1700;++rep){\n        const int\
    \ n=15+rng()%49,sigma=1+rng()%7;\n        V a(n),w(n);\n        for(auto& x:a)x=rng()%sigma;\n\
    \        for(auto& x:w)x=I(rng()%37)-16;\n        T t;\n        for(int j=0;j<1+rep%5;++j){\n\
    \            int lo=1+rng()%24,hi=lo+rng()%57,k=1+rng()%6,u=k+rng()%15;\n    \
    \        if(rep%6==0)hi=std::numeric_limits<int>::max();\n            if(rep%5==0)u=std::numeric_limits<int>::max();\n\
    \            t.push_back({lo,hi,k,u,I(rng()%29)-11,I(rng()%15)-8,(rng()&1)!=0});\n\
    \        }\n        if(rep%11==0){a[0]=INT64_MIN;a[1]=INT64_MAX;w[1]=INT64_MIN;t[0].base=INT64_MIN;t[0].per_symbol=INT64_MAX;}\n\
    \        if(rep%17==0){w[0]=INT64_MAX; t[0].base=INT64_MAX;t[0].per_symbol=INT64_MIN;}\n\
    \        check(a,w,t);\n    }\n    for(bool overlap:{false,true}){\n        V\
    \ a(73,-2),w(a.size(),INT64_MAX);\n        T tiers{ {1,73,1,INT32_MAX,INT64_MAX,INT64_MIN,overlap},\
    \ {1,1,1,99,INT64_MIN,-7,overlap} };\n        check(a,w,tiers);\n    }\n    check(V{0,1,0,0,0,1},V(6,2),T{\
    \ {1,1,1,30,2,0,true}, {2,99,1,30,1,0,true} });\n    check(V{0,0,0,0},V(4,2),T{\
    \ {1,4,1,4,2,0,false} });\n    V w(7,4);\n    std::string_view s(\"a\\0b\\xff\"\
    \ \"a\\0b\",7);\n    V symbols{97,0,98,255,97,0,98};\n    T tiers{ {1,16,1,7,1,1,true}\
    \ };\n    assert(S::solve(s,w,tiers).cost==S::solve(symbols,w,tiers).cost);\n\
    \    bool caught=false;\n    try{(void)S::solve(s,w,tiers,{false,0});}catch(const\
    \ std::length_error&){caught=true;}assert(caught);\n    caught=false;try{(void)S::solve(s,{});}catch(const\
    \ std::invalid_argument&){caught=true;}assert(caught);\n    caught=false;try{(void)S::solve(std::string_view{},\
    \ {},T{ {0,1,1,1,0,0,false} });}\n        catch(const std::invalid_argument&){caught=true;}assert(caught);\n\
    \    std::cout<<\"2044 exhaustive binary configurations, 1700 weighted oracles,\
    \ sequential decoding and guard tests passed\\n\";\n}\n"
  dependsOn:
  - fast/string/MinCostBackcopyParse.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: tests/min_cost_backcopy_parse.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:26:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/min_cost_backcopy_parse.cpp
layout: document
redirect_from:
- /library/tests/min_cost_backcopy_parse.cpp
- /library/tests/min_cost_backcopy_parse.cpp.html
title: tests/min_cost_backcopy_parse.cpp
---
