---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/OfflineDistinctCount.hpp
    title: "\u9759\u7684\u533A\u9593\u306E\u7570\u306A\u308B\u5024\u306E\u500B\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  - icon: ':warning:'
    path: fast/string/OfflineDistinctSubstringRanges.hpp
    title: "\u5404\u4F4D\u7F6E\u533A\u9593\u306B\u73FE\u308C\u308B\u7570\u306A\u308B\
      \u90E8\u5206\u6587\u5B57\u5217\u306E\u500B\u6570\u3068\u9577\u3055\u306E\u548C"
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
    \ fast/string/OfflineDistinctSubstringRanges.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../fast/string/OfflineDistinctSubstringRanges.hpp\"\n#include\
    \ <algorithm>\n#include <array>\n#include <chrono>\n#include <cstdint>\n#include\
    \ <cstdlib>\n#include <iostream>\n#include <random>\n#include <string>\n#include\
    \ <tuple>\n#include <utility>\n#include <vector>\nusing I=__int128_t;\nusing S=eez::fast::OfflineDistinctSubstringRanges;\n\
    using Ans=S::Result;\nusing Q=std::pair<int,int>;\nclass SAM{\n    struct State{std::array<int,26>\
    \ to{};int len=0,par=-1;};\n    std::vector<State> s;\n    int last=0;\npublic:\n\
    \    explicit SAM(int n){s.reserve(2*n+1);s.emplace_back();}\n    void clear(){s.resize(1);s[0]=State{};last=0;}\n\
    \    int extend(int x){\n       const int a=s.size();s.emplace_back();s[a].len=s[last].len+1;\n\
    \       int p=last;\n       while(p>=0&&!s[p].to[x]){s[p].to[x]=a;p=s[p].par;}\n\
    \       if(p<0)s[a].par=0;\n       else{\n           const int b=s[p].to[x];\n\
    \           if(s[p].len+1==s[b].len)s[a].par=b;\n           else{\n          \
    \    int c=s.size();s.push_back(s[b]);s[c].len=s[p].len+1;\n              while(p>=0&&s[p].to[x]==b){s[p].to[x]=c;p=s[p].par;}\n\
    \              s[a].par=s[b].par=c;\n           }\n       }\n       last=a;return\
    \ a;\n    }\n    int size()const{return s.size();}\n    int len(int i)const{return\
    \ s[i].len;}\n    int par(int i)const{return s[i].par;}\n};\nstd::vector<Ans>\
    \ grouped(std::string s,std::vector<Q> q,int K,int U){\n  const int n=s.size();\n\
    \  std::vector<int> mx(n+1),mn(n+1);std::iota(mn.begin(),mn.end(),0);\n  long\
    \ long left=0,right=0;\n  for(auto [l,r]:q){mx[l]=std::max(mx[l],r-l);mn[r]=std::min(mn[r],l);}\n\
    \  for(int i=0;i<=n;++i){left+=mx[i];right+=i-mn[i];}\n  if(right<left){std::reverse(s.begin(),s.end());for(auto&\
    \ [l,r]:q){const int h=l;l=n-r;r=n-h;}}\n  std::vector<std::tuple<int,int,int>>\
    \ ord;\n  for(int i=0;i<int(q.size());++i){const auto [l,r]=q[i];if(l<r)ord.emplace_back(l,r,i);}\n\
    \  std::sort(ord.begin(),ord.end());\n  SAM sam(n);std::vector<Ans> out(q.size());\n\
    \  int prev=-1,end=0;Ans score;\n  for(auto [l,r,i]:ord){\n    if(l!=prev){sam.clear();prev=l;end=l;score={};}\n\
    \    while(end<r){\n      const int a=sam.extend(s[end++]-'a');\n      const int\
    \ w=std::max(K,sam.len(sam.par(a))+1),z=std::min(U,sam.len(a));\n      if(w<=z){score.count+=z-w+1;score.total_length+=(I(w)+z)*(z-w+1)/2;}\n\
    \    }\n    out[i]=score;\n  }\n  return out;\n}\nstatic void stress(){\n  std::mt19937_64\
    \ rng(21987604);\n  constexpr int n=200000,qn=200000;\n  for(int periodic=0;periodic<2;++periodic){\n\
    \    std::string a(n,'a');for(int i=0;i<n;++i)a[i]=char('a'+(periodic?i%3:rng()%26));\n\
    \    std::vector<S::Query> qs(qn);\n    for(auto& z:qs){z.l=rng()%(n-2000);z.r=z.l+2000+rng()%(n-z.l-1999);}\n\
    \    auto t=std::chrono::steady_clock::now();\n    auto ans=S::solve(a,qs);\n\
    \    auto c=std::chrono::steady_clock::now();\n    for(int i=0;i<qn;++i){\n  \
    \      I w=qs[i].r-qs[i].l;\n        if(ans[i].count<1 || ans[i].count>w*(w+1)/2\
    \ || ans[i].total_length<ans[i].count ||\n           ans[i].total_length>w*(w+1)*(w+2)/6)std::abort();\n\
    \        if(periodic){\n            // Three values for every length <=w-2, then\
    \ 2 and 1 respectively.\n            Ans expected{static_cast<std::int64_t>(3*(w-2)+3),\n\
    \                         3*(w-2)*(w-1)/2+2*(w-1)+w};\n            if(ans[i]!=expected)std::abort();\n\
    \        }else if(i%9137==0){\n            if(ans[i]!=grouped(a,{{qs[i].l,qs[i].r}},1,n)[0])std::abort();\n\
    \        }\n    }\n    std::cout<<\"N=Q=200000 periodic \"<<periodic<<\" \"<<std::chrono::duration<double,std::milli>(c-t).count()\n\
    \      <<\" ms all bounds + \"<<(periodic?\"all exact closed forms\":\"22 independent\
    \ SAM windows\")<<std::endl;\n  }\n}\nint main(int argc,char**){\n  if(argc>1){stress();return\
    \ 0;}\n  std::mt19937_64 rng(744293);\n  for(auto [n,qn,alpha,shape,k,u]:std::vector<std::tuple<int,int,int,int,int,int>>{\n\
    \      {24000,2800,26,0,1,24000},{24000,2800,4,0,3,1200},\n      {24000,2800,26,1,1,24000},{60000,35000,26,2,1,60000},\n\
    \      {60000,35000,4,3,2,290},{24000,4,26,0,1,24000},\n      {24000,2800,1,0,1,24000},{24000,2800,6,0,7,7}\n\
    \  }){\n    std::string s(n,'a');for(auto& c:s)c=char('a'+rng()%alpha);\n    std::vector<Q>\
    \ baseline;\n    std::vector<S::Query> qs(qn);\n    for(auto& z:qs){\n      if(shape==2){z.l=0;z.r=1+rng()%n;}\n\
    \      else if(shape==3){z.l=rng()%n;z.r=n;}\n      else{z.l=rng()%(n/2);z.r=z.l+(shape==0?n/3+rng()%(n/8):1+rng()%12);}\n\
    \      baseline.emplace_back(z.l,z.r);\n    }\n    std::vector<double> ms[2];\n\
    \    for(int r=0;r<5;++r){\n      std::vector<Ans> a[2];\n      for(int j=0;j<2;++j){\n\
    \        int i=(r+j)%2;\n        auto t=std::chrono::steady_clock::now();\n  \
    \      a[i]=i?S::solve(s,qs,{k,u}):grouped(s,baseline,k,u);\n        ms[i].push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count());\n\
    \      }\n      if(a[0]!=a[1])std::abort();\n    }\n    for(auto& d:ms)std::sort(d.begin(),d.end());\n\
    \    std::cout<<n<<\" / \"<<qn<<\" sigma=\"<<alpha<<\" shape=\"<<shape<<\" K=\"\
    <<k<<\" U=\"<<u\n       <<\" grouped=\"<<ms[0][2]<<\" ms auto=\"<<ms[1][2]<<\"\
    \ ms\"<<std::endl;\n  }\n}\n"
  dependsOn:
  - fast/string/OfflineDistinctSubstringRanges.hpp
  - daily/data-structure/OfflineDistinctCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: benchmarks/offline_distinct_substring_ranges.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:29:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/offline_distinct_substring_ranges.cpp
layout: document
redirect_from:
- /library/benchmarks/offline_distinct_substring_ranges.cpp
- /library/benchmarks/offline_distinct_substring_ranges.cpp.html
title: benchmarks/offline_distinct_substring_ranges.cpp
---
