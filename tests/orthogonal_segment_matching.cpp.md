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
  code: "#include \"../fast/geometry/OrthogonalSegmentMatching.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\nusing S=eez::fast::OrthogonalSegmentMatching;\n\
    using I=S::I64;using Hs=std::vector<S::Horizontal>;using Vs=std::vector<S::Vertical>;\n\
    static bool contact(S::Horizontal h,S::Vertical v){\n    return h.l<=v.x && v.x<=h.r\
    \ && v.b<=h.y && h.y<=v.t;\n}\nstatic int brute(const Hs& h,const Vs& v){\n  \
    \  std::vector<int> mate(v.size(),-1);\n    std::vector<bool> seen(v.size());\n\
    \    auto dfs=[&](auto&& dfs,int u)->bool{\n        for(int j=0;j<int(v.size());++j)if(!seen[j]\
    \ && contact(h[u],v[j])){\n            seen[j]=true;\n            if(mate[j]<0\
    \ || dfs(dfs,mate[j])){mate[j]=u;return true;}\n        }\n        return false;\n\
    \    };\n    int m=0;\n    for(int u=0;u<int(h.size());++u){std::fill(seen.begin(),seen.end(),false);m+=dfs(dfs,u);}\n\
    \    return m;\n}\nstatic void certificate(const Hs& h,const Vs& v,const S::Result&\
    \ ans,int want,bool check_all=true){\n    assert(ans.horizontal_mate.size()==h.size()\
    \ && ans.vertical_mate.size()==v.size());\n    assert(ans.size==want && ans.horizontal_cover.size()+ans.vertical_cover.size()==std::size_t(want));\n\
    \    int cardinal=0;\n    std::vector<bool> lc(h.size()),rc(v.size());\n    for(int\
    \ i:ans.horizontal_cover){assert(i>=0 && i<int(h.size()) && !lc[i]);lc[i]=true;}\n\
    \    for(int i:ans.vertical_cover){assert(i>=0 && i<int(v.size()) && !rc[i]);rc[i]=true;}\n\
    \    for(int i=0;i<int(h.size());++i){\n        int j=ans.horizontal_mate[i];\n\
    \        assert(j>=-1 && j<int(v.size()));\n        if(j>=0){++cardinal;assert(ans.vertical_mate[j]==i\
    \ && contact(h[i],v[j]));}\n        if(check_all)for(int k=0;k<int(v.size());++k)if(contact(h[i],v[k]))assert(lc[i]\
    \ || rc[k]);\n    }\n    for(int j=0;j<int(v.size());++j){\n        int u=ans.vertical_mate[j];assert(u>=-1\
    \ && u<int(h.size()));\n        if(u>=0)assert(ans.horizontal_mate[u]==j);\n \
    \   }\n    assert(cardinal==want);\n}\nstatic void check(const Hs& h,const Vs&\
    \ v){\n    int best=brute(h,v);\n    certificate(h,v,S::solve(h,v,{0,3'000'000}),best);\n\
    \    certificate(h,v,S::solve(h,v,{3,3'000'000}),best);\n    certificate(h,v,S::solve(h,v),best);\n\
    }\nint main(){\n    std::mt19937_64 gen(1280849);\n    for(int t=0;t<4600;++t){\n\
    \        Hs h(gen()%30);Vs v(gen()%30);\n        auto x=[&]()->I{\n          \
    \  if(t%13==0 && gen()%4==0)return gen()%2?INT64_MIN:INT64_MAX;\n            return\
    \ I(gen()%41)-20;\n        };\n        for(auto& p:h){I a=x(),b=x();p={std::min(a,b),std::max(a,b),x()};}\n\
    \        for(auto& p:v){I a=x(),b=x();p={x(),std::min(a,b),std::max(a,b)};}\n\
    \        if(t%5==0 && h.size()>1)h[0]=h[1];\n        if(t%7==0 && v.size()>1)v[0]=v[1];\n\
    \        check(h,v);\n    }\n    check(Hs{ {INT64_MIN,INT64_MAX,INT64_MIN},{INT64_MAX,INT64_MAX,0},\n\
    \              {5,5,5},{5,5,5} },\n          Vs{ {INT64_MIN,INT64_MIN,INT64_MAX},{INT64_MAX,0,0},{5,5,5}\
    \ });\n    check(Hs{},Vs{ {0,0,0} });check(Hs{ {0,0,0} },Vs{});\n    check(Hs(60,{0,0,0}),Vs(51,{0,0,0}));\n\
    \    {\n        int n=9000;Hs h;Vs v;h.reserve(n);v.reserve(n);\n        for(int\
    \ i=0;i<n;++i){\n            h.push_back(i==n-1?S::Horizontal{0,0,0}:S::Horizontal{i,i+1,0});v.push_back({i,0,0});\n\
    \        }\n        auto out=S::solve(h,v,{0,12'000'000});\n        certificate(h,v,out,n,false);\n\
    \        assert(int(out.horizontal_cover.size())==n && out.vertical_cover.empty());\n\
    \    }\n    bool bad=false;\n    try{(void)S::solve(Hs{ {1,0,0} },Vs{});}catch(const\
    \ std::invalid_argument&){bad=true;}\n    assert(bad);bad=false;\n    try{(void)S::solve(Hs{},Vs{\
    \ {0,1,0} });}catch(const std::invalid_argument&){bad=true;}\n    assert(bad);bad=false;\n\
    \    try{(void)S::solve(Hs(3,{0,0,0}),Vs(3,{0,0,0}),{1,5});}catch(const std::length_error&){bad=true;}\n\
    \    assert(bad);\n    certificate(Hs(3,{0,0,0}),Vs(3,{0,0,0}),S::solve(Hs(3,{0,0,0}),Vs(3,{0,0,0}),{9,0}),3);\n\
    \    std::cout<<\"4600 random cases x3 routes with full matching/cover proof,\
    \ extrema and 9000-step alternating control passed\\n\";\n}\n"
  dependsOn:
  - fast/geometry/OrthogonalSegmentMatching.hpp
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: tests/orthogonal_segment_matching.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:29:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/orthogonal_segment_matching.cpp
layout: document
redirect_from:
- /library/tests/orthogonal_segment_matching.cpp
- /library/tests/orthogonal_segment_matching.cpp.html
title: tests/orthogonal_segment_matching.cpp
---
