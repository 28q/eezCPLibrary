---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/dp/SparseAffineChain.hpp
    title: "2\u5217\u306E\u5019\u88DC\u4F4D\u7F6E\u304B\u3089\u30AE\u30E3\u30C3\u30D7\
      \u7F70\u5247\u4ED8\u304D\u6700\u5927\u5F97\u70B9\u306E\u5897\u52A0\u5217\u3092\
      \u9078\u3076"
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
    \ fast/dp/SparseAffineChain.hpp: line 3: #pragma once found in a non-first line\n"
  code: "#include \"../fast/dp/SparseAffineChain.hpp\"\n#include <cassert>\n#include\
    \ <climits>\n#include <iostream>\n#include <random>\nusing S=eez::fast::SparseAffineChain;\n\
    using V=std::vector<S::Anchor>;\nusing W=S::Wide;\nusing I=S::I64;\nstatic W loss(I\
    \ from,I to,S::Gap g) {\n    I skipped=to-from-1;\n    assert(skipped>=0);\n \
    \   return skipped ? W(g.open)+W(skipped-1)*g.extend : 0;\n}\nstatic W witness(const\
    \ V& a,const std::vector<int>& idx,S::Gap x,S::Gap y){\n    W v=0; int last=-1;\n\
    \    for(int i:idx) {\n        assert(i>=0 && i<(int)a.size());\n        v+=a[i].score;\n\
    \        if(last>=0) {\n            assert(a[i].row>a[last].row && a[i].col>a[last].col);\n\
    \            v-=loss(a[last].row,a[i].row,x);\n            v-=loss(a[last].col,a[i].col,y);\n\
    \        }\n        last=i;\n    }\n    return v;\n}\nstatic std::vector<int>\
    \ order(const V& a){\n    std::vector<int> p(a.size()); std::iota(p.begin(),p.end(),0);\n\
    \    std::stable_sort(p.begin(),p.end(),[&](int i,int j){return a[i].row<a[j].row;});\n\
    \    return p;\n}\nstatic W masks(const V& a,S::Gap x,S::Gap y) {\n    auto ids=order(a);\
    \ W answer=0;\n    for(int bits=1;bits<(1<<(int)a.size());++bits) {\n        int\
    \ last=-1; W s=0;\n        bool ok=true;\n        for(int i:ids) if((bits>>i)&1)\
    \ {\n            if(last!=-1) {\n                if(a[last].col>=a[i].col || a[last].row>=a[i].row){ok=false;break;}\n\
    \                W gap=loss(a[last].row,a[i].row,x)+loss(a[last].col,a[i].col,y);\n\
    \                // Only used for small coordinates/weights, never on int64-extreme\
    \ stress.\n                s-=gap;\n            }\n            s+=a[i].score;\
    \ last=i;\n        }\n        if(ok) answer=std::max(answer,s);\n    }\n    return\
    \ answer;\n}\nstatic W quad(const V& a,S::Gap x,S::Gap y) {\n    auto ids=order(a);\
    \ std::vector<W> dp(a.size()); W answer=0;\n    for(int i:ids){\n        W best=0;\n\
    \        for(int j:ids) {\n            if(a[j].row>=a[i].row) break;\n       \
    \     if(a[j].col>=a[i].col || dp[j]<=0) continue;\n            best=std::max(best,dp[j]-loss(a[j].row,a[i].row,x)-loss(a[j].col,a[i].col,y));\n\
    \        }\n        answer=std::max(answer,dp[i]=best+a[i].score);\n    }\n  \
    \  return answer;\n}\nstatic void check(const V& a,S::Gap x,S::Gap y,W expected)\
    \ {\n    auto r=S::solve(a,x,y);\n    assert(r.score==expected && witness(a,r.anchor_ids,x,y)==expected);\n\
    \    auto s=S::solve(a,x,y,false); assert(s.score==expected && s.anchor_ids.empty());\n\
    }\nint main(){\n    std::mt19937_64 rng(20261222);\n    for(int t=0;t<1000;++t){\n\
    \        V a(rng()%12); for(auto& p:a) p={I(rng()%12),I(rng()%11),I(rng()%30)-12};\n\
    \        S::Gap x{I(rng()%13),I(rng()%13)},y{I(rng()%13),I(rng()%13)};\n     \
    \   check(a,x,y,masks(a,x,y));\n    }\n    for(int t=0;t<1400;++t){\n        V\
    \ a(41+rng()%110);\n        int d=10*(1+t%6); I o=t%7==0 ? INT64_MAX-800 : 0;\n\
    \        for(auto& p:a) p={o+I(rng()%d),o+I(rng()%d),I(rng()%160)-65};\n     \
    \   S::Gap x{I(rng()%20),I(rng()%20)},y{I(rng()%20),I(rng()%20)};\n        if(t%5==0)\
    \ {x.open=x.extend;y.open=y.extend;}\n        check(a,x,y,quad(a,x,y));\n    }\n\
    \    for(int i=0;i<6;++i) {\n        V a(100); const I m=INT64_MAX;\n        for(int\
    \ j=0;j<100;++j) {\n            I z=m-100+j;\n            a[j]={z,z,(j%7==0 &&\
    \ i==1) ? INT64_MIN : m};\n        }\n        a[0]={0,0,m}; a[1]={0,m-90,m}; a[2]={m-80,0,m};\n\
    \        std::shuffle(a.begin(),a.end(),rng);\n        S::Gap x{m-i,m}, y{m,m-(i%2)};\n\
    \        check(a,x,y,quad(a,x,y));\n    }\n    V a{ {0,0,10},{1,1,-1},{2,2,10}\
    \ };\n    check(a,{10,1},{10,1},19); // negative-reward anchor bridges two openings\n\
    \    check({}, {2,0},{0,1},0);\n    V none(100,{1,1,INT64_MIN}); check(none,{0,0},{0,0},0);\n\
    \    bool caught=false;\n    try { (void)S::solve({}, {-1,0},{1,1}); } catch(const\
    \ std::invalid_argument&) { caught=true; }\n    assert(caught); caught=false;\n\
    \    try { (void)S::solve(V{ {-1,0,-1} }, {0,0},{0,0}); } catch(const std::invalid_argument&)\
    \ { caught=true; }\n    assert(caught);\n    std::cout<<\"1000 exhaustive + 1400\
    \ quadratic + signed-width/bridge/invalid controls passed\\n\";\n}\n"
  dependsOn:
  - fast/dp/SparseAffineChain.hpp
  isVerificationFile: false
  path: tests/sparse_affine_chain.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:15:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sparse_affine_chain.cpp
layout: document
redirect_from:
- /library/tests/sparse_affine_chain.cpp
- /library/tests/sparse_affine_chain.cpp.html
title: tests/sparse_affine_chain.cpp
---
