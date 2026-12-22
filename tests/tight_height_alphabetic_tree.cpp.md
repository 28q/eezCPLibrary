---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/dp/TightHeightAlphabeticTree.hpp
    title: "\u9806\u5E8F\u3064\u304D\u8449\u306E\u9AD8\u3055\u5236\u9650\u4E8C\u5206\
      \u6728\uFF08\u6DF1\u3055\u5225\u306E\u8CBB\u7528\uFF09"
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
    \ fast/dp/TightHeightAlphabeticTree.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../fast/dp/TightHeightAlphabeticTree.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\nusing S=eez::fast::TightHeightAlphabeticTree;\n\
    using I=S::I64;using W=S::Wide;using V=std::vector<I>;\nusing C=S::Cost;using\
    \ Table=std::vector<std::vector<C>>;\nconstexpr W inf=W(1)<<120;\nusing Shapes=std::vector<std::vector<int>>;\n\
    static std::vector<Shapes> shapes(int n) {\n    std::vector<Shapes> out(n+1);out[0].push_back({});out[1].push_back({0});\n\
    \    for(int m=2;m<=n;++m)for(int l=1;l<m;++l){\n        for(const auto& a:out[l])for(const\
    \ auto& b:out[m-l]){\n            std::vector<int> depths;\n            for(int\
    \ x:a)depths.push_back(x+1);\n            for(int x:b)depths.push_back(x+1);\n\
    \            out[m].push_back(std::move(depths));\n        }\n    }\n    return\
    \ out;\n}\ntemplate<class F> static W shape_optimum(const Shapes& shapes,F cost,int\
    \ h){\n    W best=inf;\n    for(const auto& d:shapes){\n        W sum=0;\n   \
    \     for(int i=0;i<int(d.size());++i){\n            W v=d[i]<=h?cost(i,d[i]):inf;\n\
    \            if(v==inf){sum=inf;break;}\n            sum+=v;\n        }\n    \
    \    best=std::min(sum,best);\n    }\n    return best;\n}\nstatic W direct_split(const\
    \ Table& a,int h) {\n    int n=int(a.size());if(!n)return 0;\n    std::vector<std::vector<W>>\
    \ dp(h+1,std::vector<W>(std::size_t(n)*n,inf));\n    for(int d=h;d>=0;--d)for(int\
    \ l=0;l<n;++l){\n        if(a[l][d])dp[d][std::size_t(l)*n+l]=*a[l][d];\n    \
    \    if(d==h)continue;\n        for(int r=l+1;r<n;++r)for(int mid=l;mid<r;++mid){\n\
    \            W x=dp[d+1][std::size_t(l)*n+mid],y=dp[d+1][std::size_t(mid+1)*n+r];\n\
    \            if(x!=inf && y!=inf)dp[d][std::size_t(l)*n+r]=std::min(dp[d][std::size_t(l)*n+r],x+y);\n\
    \        }\n    }\n    return dp[0][n-1];\n}\ntemplate<class F> static void witness(const\
    \ S::Result& out,int n,int h,F cost) {\n    assert(int(out.depths.size())==n);\n\
    \    W w=0;std::vector<int> stack;\n    for(int i=0;i<n;++i){\n        int depth=out.depths[i];assert(depth>=0\
    \ && depth<=h);\n        W v=cost(i,depth);assert(v!=inf);w+=v;\n        stack.push_back(depth);\n\
    \        while(stack.size()>1 && stack[stack.size()-2]==stack.back()){\n     \
    \       stack.pop_back();assert(stack.back()>0);--stack.back();\n        }\n \
    \   }\n    assert(w==out.cost && stack==(n?std::vector<int>{0}:std::vector<int>{}));\n\
    }\nstatic void check(const Table& a,int h,W best){\n    auto cost=[&](int i,int\
    \ d){return a[i][d];};\n    auto r=S::solve(a.size(),h,cost);\n    auto z=S::solve(a.size(),h,cost,{false});\n\
    \    assert(bool(r)==(best!=inf) && bool(z)==bool(r));\n    if(r){\n        assert(r->cost==best\
    \ && z->cost==best && z->depths.empty());\n        witness(*r,int(a.size()),h,[&](int\
    \ i,int d){return cost(i,d)?W(*cost(i,d)):inf;});\n    }\n}\nint main(){\n   \
    \ const auto full=shapes(9);\n    std::mt19937_64 gen(9765);\n    for(int t=0;t<4300;++t){\n\
    \        int n=gen()%10,h=gen()%8;\n        Table a(n,std::vector<C>(h+1));\n\
    \        for(auto& row:a)for(auto& p:row)if(t%3 || gen()%5){\n            p=I(gen()%45)-21;\n\
    \            if(t%7==0 && gen()%3==0)p=gen()%2?INT64_MIN:INT64_MAX;\n        }\n\
    \        auto at=[&](int i,int d){return a[i][d]?W(*a[i][d]):inf;};\n        check(a,h,shape_optimum(full[n],at,h));\n\
    \    }\n    for(int t=0;t<415;++t){\n        int h=3+gen()%5,n=8+gen()%39;\n \
    \       if(t%5==0)n=std::min(55,(1<<h)-int(gen()%4));\n        Table a(n,std::vector<C>(h+1));\n\
    \        for(auto& row:a)for(auto& p:row)if(t%4 || gen()%4)p=I(gen()%1289)-662;\n\
    \        check(a,h,direct_split(a,h));\n    }\n    for(V w:{V{},V{INT64_MAX},V{1,2},V{INT64_MIN,1,INT64_MAX},V{-4,-7,4,9,2}}){\n\
    \        for(int h=0;h<=7;++h){\n            auto at=[&](int i,int d){return W(w[i])*d;};\n\
    \            W best=shape_optimum(full[w.size()],at,h);\n            auto r=S::weighted(w,h);\n\
    \            assert(bool(r)==(best!=inf));\n            if(r){assert(r->cost==best);witness(*r,int(w.size()),h,at);}\n\
    \        }\n    }\n    check(Table(3,std::vector<C>{std::nullopt,std::nullopt,1}),2,inf);\n\
    \    {\n        int n=8191,h=13;\n        auto cost=[&](int i,int d)->C{\n   \
    \         if(d==h)return 10;\n            if(d==h-1)return i%2?I(-999):I(i);\n\
    \            return std::nullopt;\n        };\n        auto r=S::solve(n,h,cost);\n\
    \        assert(r && r->cost==I(n-1)*10 && r->depths[0]==h-1);\n        witness(*r,n,h,[&](int\
    \ i,int d){return cost(i,d)?W(*cost(i,d)):inf;});\n    }\n    int calls=0;\n \
    \   auto f=[&](int i,int d){++calls;return I(i)-d;};\n    assert(S::solve(0,62,f)->cost==0\
    \ && calls==0);\n    assert(S::solve(1,62,f,{true,0,0})->depths==std::vector<int>{0});\n\
    \    assert(S::solve(2,62,f,{true,0,0})->depths==std::vector<int>({1,1}));\n \
    \   bool caught=false;calls=0;\n    try{(void)S::solve(80,62,f);}catch(const std::length_error&){caught=true;}\n\
    \    assert(caught && calls==0);caught=false;\n    try{(void)S::solve(17,5,f,{false,100,50});}catch(const\
    \ std::length_error&){caught=true;}\n    assert(caught && calls==0);caught=false;\n\
    \    try{(void)S::solve(0,63,f);}catch(const std::invalid_argument&){caught=true;}\n\
    \    assert(caught);\n    std::cout<<\"4300 enumerated-shape and 415 independent\
    \ split oracles, signed and guard cases passed\\n\";\n}\n"
  dependsOn:
  - fast/dp/TightHeightAlphabeticTree.hpp
  isVerificationFile: false
  path: tests/tight_height_alphabetic_tree.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:08:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/tight_height_alphabetic_tree.cpp
layout: document
redirect_from:
- /library/tests/tight_height_alphabetic_tree.cpp
- /library/tests/tight_height_alphabetic_tree.cpp.html
title: tests/tight_height_alphabetic_tree.cpp
---
