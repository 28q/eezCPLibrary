---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/string/WeightedCommonBlocks.hpp
    title: "\u9577\u3055\u5236\u9650\u3064\u304D\u5171\u901A\u30D6\u30ED\u30C3\u30AF\
      \u90E8\u5206\u5217\uFF08\u4F4D\u7F6E\u91CD\u307F\u30FB\u5FA9\u5143\uFF09"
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
    \ fast/string/WeightedCommonBlocks.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../fast/string/WeightedCommonBlocks.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\nusing S=eez::fast::WeightedCommonBlocks;using\
    \ V=std::vector<S::I64>;using W=S::Wide;\nstatic W enumerate(const V& a,const\
    \ V& b,const V& x,const V& y,int k,int u,S::I64 bonus,int row=0,int col=0){\n\
    \    W best=0;\n    for(int i=row;i<(int)a.size();++i) for(int j=col;j<(int)b.size();++j)\
    \ {\n        W reward=bonus;\n        for(int l=1;l<=u && i+l<=(int)a.size() &&\
    \ j+l<=(int)b.size();++l) {\n            if(a[i+l-1]!=b[j+l-1]) break;\n     \
    \       reward+=W(x[i+l-1])+y[j+l-1];\n            if(l>=k) best=std::max(best,reward+enumerate(a,b,x,y,k,u,bonus,i+l,j+l));\n\
    \        }\n    }\n    return best;\n}\nstatic W grid(const V& a,const V& b,const\
    \ V& x,const V& y,int k,int u,S::I64 bonus){\n    const int n=int(a.size()),m=int(b.size());\n\
    \    std::vector<std::vector<W>> d(n+1,std::vector<W>(m+1));\n    for(int i=1;i<=n;++i)for(int\
    \ j=1;j<=m;++j){\n        W v=std::max(d[i-1][j],d[i][j-1]),r=bonus;\n       \
    \ for(int l=1;l<=std::min({u,i,j});++l){\n            if(a[i-l]!=b[j-l]) break;\n\
    \            r+=W(x[i-l])+y[j-l];\n            if(l>=k)v=std::max(v,r+d[i-l][j-l]);\n\
    \        }\n        d[i][j]=v;\n    }\n    return d[n][m];\n}\nstatic void check(const\
    \ V& a,const V& b,const V& x,const V& y,int k,int u,S::I64 bonus,W answer) {\n\
    \    for(auto method:{S::Method::automatic,S::Method::sparse,S::Method::dense})\
    \ for(bool witness:{false,true}){\n        auto r=S::solve(a,b,x,y,k,u,bonus,{method,witness});\n\
    \        assert(r.score==answer);\n        if(!witness){assert(r.blocks.empty());continue;}\n\
    \        int row=0,col=0; W v=0;\n        for(auto p:r.blocks) {\n           \
    \ assert(p.row>=row && p.col>=col && p.length>=k && p.length<=u);\n          \
    \  assert(p.row+p.length<=(int)a.size() && p.col+p.length<=(int)b.size());\n \
    \           for(int t=0;t<p.length;++t){\n                assert(a[p.row+t]==b[p.col+t]);v+=W(x[p.row+t])+y[p.col+t];\n\
    \            }\n            v+=bonus;row=p.row+p.length;col=p.col+p.length;\n\
    \        }\n        assert(v==answer);\n    }\n}\nint main(){\n    std::mt19937_64\
    \ rng(831201);\n    for(int t=0;t<2200;++t){\n        V a(rng()%8),b(rng()%8),x(a.size()),y(b.size());\n\
    \        for(auto& p:a)p=rng()%3;\n        for(auto& p:b)p=rng()%3;\n        for(auto&\
    \ p:x)p=int(rng()%11)-5;\n        for(auto& p:y)p=int(rng()%11)-5;\n        int\
    \ k=1+rng()%5,u=k+rng()%7,bonus=int(rng()%19)-9;\n        check(a,b,x,y,k,u,bonus,enumerate(a,b,x,y,k,u,bonus));\n\
    \    }\n    for(int t=0;t<340;++t){\n        V a(15+rng()%65),b(12+rng()%93),x(a.size()),y(b.size());\n\
    \        int sigma=1+rng()%5;\n        for(auto& p:a)p=rng()%sigma;\n        for(auto&\
    \ p:b)p=rng()%sigma;\n        for(auto& p:x)p=int(rng()%31)-17;\n        for(auto&\
    \ p:y)p=int(rng()%21)-8;\n        if(t%9==0){a[0]=b[0]=INT64_MIN; a[1]=b[1]=INT64_MAX;x[0]=y[0]=INT64_MAX;x[1]=INT64_MIN;}\n\
    \        int k=1+rng()%11,u=t%7==0?INT32_MAX:k+int(rng()%20);\n        S::I64\
    \ bonus=t%13==1?INT64_MIN:t%13==2?INT64_MAX:int(rng()%21)-10;\n        check(a,b,x,y,k,u,bonus,grid(a,b,x,y,k,u,bonus));\n\
    \    }\n    for(int k:{1,2,3,5,6,9,15}) {\n        V a(63),b(72),x(a.size()),y(b.size());\n\
    \        for(auto& p:a)p=rng()%20;\n        for(auto& p:b)p=rng()%20;\n      \
    \  for(auto& p:x)p=int(rng()%29)-13;\n        for(auto& p:y)p=int(rng()%23)-8;\n\
    \        std::copy_n(a.begin()+5,20,b.begin()+12);\n        std::copy_n(a.begin()+40,21,b.begin()+38);\n\
    \        for(int u:{k,k+2,INT32_MAX})check(a,b,x,y,k,u,-13,grid(a,b,x,y,k,u,-13));\n\
    \    }\n    V a(112,7),b(103,7),x(a.size(),INT64_MAX),y(b.size(),INT64_MIN);\n\
    \    check(a,b,x,y,2,INT32_MAX,INT64_MAX,grid(a,b,x,y,2,INT32_MAX,INT64_MAX));\n\
    \    S::Options op; op.max_sparse_matches=0; op.max_dense_cells=20000;\n    assert(S::solve(a,b,x,y,3,4,0,op).method==S::Method::dense);\n\
    \    op.max_dense_cells=0; bool caught=false;\n    try{(void)S::solve(a,b,x,y,3,4,0,op);}catch(const\
    \ std::length_error&){caught=true;} assert(caught);\n    op={S::Method::dense,false,3000000,0};caught=false;\n\
    \    try{(void)S::solve(a,b,x,y,3,4,0,op);}catch(const std::length_error&){caught=true;}\
    \ assert(caught);\n    caught=false;try{(void)S::solve(a,b,x,{},0,3);}catch(const\
    \ std::invalid_argument&){caught=true;}assert(caught);\n    std::string_view s=\"\
    xabcyde\",t=\"abcZZde\"; V w1(s.size(),1),w2(t.size());\n    assert(S::longest(s,t,2,3).score==5\
    \ && S::solve(s,t,w1,w2,2,3).score==5);\n    std::cout<<\"2200 enumerated + 340\
    \ independent grids incl extremes; all route/witness controls passed\\n\";\n}\n"
  dependsOn:
  - fast/string/WeightedCommonBlocks.hpp
  isVerificationFile: false
  path: tests/weighted_common_blocks.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:26:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/weighted_common_blocks.cpp
layout: document
redirect_from:
- /library/tests/weighted_common_blocks.cpp
- /library/tests/weighted_common_blocks.cpp.html
title: tests/weighted_common_blocks.cpp
---
