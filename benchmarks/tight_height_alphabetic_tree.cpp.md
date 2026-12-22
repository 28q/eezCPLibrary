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
  code: "#include \"../fast/dp/TightHeightAlphabeticTree.hpp\"\n#include <chrono>\n\
    #include <cstdlib>\n#include <iostream>\n#include <random>\n#include <unordered_map>\n\
    using namespace std;\nusing S=eez::fast::TightHeightAlphabeticTree;\nusing I=S::I64;\n\
    using W=S::Wide;\nusing Table=vector<vector<S::Cost>>;\nconstexpr W inf=W(1)<<120;\n\
    // Independent interval-tree DP; prune oversized subtrees and compute full\n//\
    \ capacity subtrees from depth-h prefix sums, rather than recursing into them.\n\
    static W intervals(const Table&c,int h){\n const int n=c.size();\n if(n==0)return\
    \ 0;\n vector<vector<W>>pref(h+1,vector<W>(n+1));\n vector<vector<int>>undef(h+1,vector<int>(n+1));\n\
    \ for(int d=0;d<=h;d++)for(int i=0;i<n;i++){\n   pref[d][i+1]=pref[d][i]+c[i][d].value_or(0);\n\
    \   undef[d][i+1]=undef[d][i]+!c[i][d];\n }\n unordered_map<uint64_t,W> memo;\n\
    \ auto rec=[&](auto&&self,int l,int r,int d)->W{\n  int cap=1<<(h-d);\n  if(r-l>cap)return\
    \ inf;\n  if(r-l==1)return c[l][d]?W(*c[l][d]):inf;\n  if(r-l==cap)return undef[h][r]!=undef[h][l]?inf:pref[h][r]-pref[h][l];\n\
    \  uint64_t key=(uint64_t(l)*(n+1)+r)*(h+1)+d;\n  auto found=memo.find(key);if(found!=memo.end())return\
    \ found->second;\n  W best=inf;for(int k=max(l+1,r-cap/2);k<=min(r-1,l+cap/2);k++){\n\
    \   W a=self(self,l,k,d+1);if(a==inf)continue;\n   W b=self(self,k,r,d+1);if(b!=inf)best=min(best,a+b);\n\
    \  }\n  return memo.emplace(key,best).first->second;\n };\n return rec(rec,0,n,0);\n\
    }\nint main(){\n    mt19937_64 gen(8521010);\n    for(auto [h,slack]:vector<pair<int,int>>{\n\
    \          {10,24},{11,144},{13,9},{10,0},{14,16344},{15,32668}\n    }){\n   \
    \     int n=(1<<h)-slack;\n        Table c(n,vector<S::Cost>(h+1));\n        for(auto&\
    \ row:c)for(auto& v:row)v=I(gen()%2001)-1000;\n        auto f=[&](int i,int d){return\
    \ c[i][d];};\n        vector<double> ms[3];W goal=intervals(c,h);\n        for(int\
    \ p=0;p<5;++p)for(int t=0;t<3;++t){\n            int mode=(p+t)%3;\n         \
    \   auto start=chrono::steady_clock::now();\n            W value=inf;\n      \
    \      if(mode==0)value=intervals(c,h);\n            else if(auto r=S::solve(n,h,f,{mode==2}))value=r->cost;\n\
    \            ms[mode].push_back(chrono::duration<double,milli>(chrono::steady_clock::now()-start).count());\n\
    \            if(value!=goal)abort();\n        }\n        for(auto& v:ms)sort(v.begin(),v.end());\n\
    \        cout<<\"N=\"<<n<<\" H=\"<<h<<\" D=\"<<slack<<\" interval_dp=\"<<ms[0][2]\n\
    \            <<\" ms score=\"<<ms[1][2]<<\" ms score+witness=\"<<ms[2][2]<<\"\
    \ ms\"<<endl;\n    }\n}\n"
  dependsOn:
  - fast/dp/TightHeightAlphabeticTree.hpp
  isVerificationFile: false
  path: benchmarks/tight_height_alphabetic_tree.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:08:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/tight_height_alphabetic_tree.cpp
layout: document
redirect_from:
- /library/benchmarks/tight_height_alphabetic_tree.cpp
- /library/benchmarks/tight_height_alphabetic_tree.cpp.html
title: benchmarks/tight_height_alphabetic_tree.cpp
---
