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
  code: "#include \"../fast/string/WeightedCommonBlocks.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <chrono>\n#include <cstdint>\n#include <cstdlib>\n\
    #include <deque>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    #include <span>\n#include <tuple>\n#include <utility>\n#include <vector>\nusing\
    \ I=std::int64_t;\nstd::vector<I> pref(const std::vector<I>& x) {\n  std::vector<I>\
    \ p(x.size()+1); for (std::size_t i=0;i<x.size();++i) p[i+1]=p[i]+x[i];return\
    \ p;\n}\n\nI dense(const std::vector<I>& a,const std::vector<I>& b,const std::vector<I>&\
    \ wa,\n  const std::vector<I>& wb,int k,int u,I bonus) {\n  const int n=a.size(),m=b.size();\n\
    \  if(k>std::min(n,m))return 0;\n  const auto pa=pref(wa),pb=pref(wb);\n  std::vector<std::vector<I>>\
    \ dp(k+1,std::vector<I>(m+1));\n  std::vector<int> old(m+1),run(m+1);\n  std::vector<std::deque<std::pair<I,int>>>\
    \ q(n+m+1);\n  for(int i=1;i<=n;++i) {\n    auto& now=dp[i%(k+1)];const auto&\
    \ prev=dp[(i-1)%(k+1)];\n    const auto& kp=dp[(i+k+2)%(k+1)];\n    for(int j=1;j<=m;++j)\
    \ {\n      run[j]= a[i-1]==b[j-1] ? old[j-1]+1 : 0;\n      I val=std::max(now[j-1],prev[j]);\n\
    \      if(run[j]>=k) {\n        auto& d=q[n+j-i];\n        if(run[j]==k)d.clear();\n\
    \        I x=kp[j-k]-pa[i-k]-pb[j-k]+bonus;\n        while(!d.empty()&&d.back().first<=x)d.pop_back();\n\
    \        d.emplace_back(x,i-k);\n        while(d.front().second<i-u)d.pop_front();\n\
    \        val=std::max(val,d.front().first+pa[i]+pb[j]);\n      }\n      now[j]=val;\n\
    \    }\n    old.swap(run);\n  }\n  return dp[n%(k+1)][m];\n}\n\nint main(){\n\
    \    using S=eez::fast::WeightedCommonBlocks;\n    std::mt19937 rng(271276);\n\
    \    for(auto [n,sigma,k,u]:std::vector<std::tuple<int,int,int,int>>{\n      \
    \  {4000,1,4,17},{5000,4,3,17},{9000,4,5,17},{9000,16,3,17},{1500,4,1,12},{32,4,2,8}\n\
    \    }){\n        std::vector<I>a(n),b(n),wa(n),wb(n);\n        for(auto& x:a)x=rng()%sigma;\n\
    \        for(auto& x:b)x=rng()%sigma;\n        for(auto& x:wa)x=int(rng()%23)-11;\n\
    \        for(auto& x:wb)x=int(rng()%23)-11;\n        std::vector<double>d,s; S::Method\
    \ picked{};\n        auto one=[&](bool ref){\n            auto t=std::chrono::steady_clock::now();S::Wide\
    \ ans;\n            if(ref)ans=dense(a,b,wa,wb,k,u,3);\n            else {auto\
    \ r=S::solve(a,b,wa,wb,k,u,3,{S::Method::automatic,false});ans=r.score;picked=r.method;}\n\
    \            auto ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count();\n\
    \            (ref?d:s).push_back(ms);return ans;\n        };\n        for(int\
    \ i=0;i<5;++i){auto x=one(i%2==0);auto y=one(i%2==1);if(x!=y)std::abort();}\n\
    \        std::sort(d.begin(),d.end());std::sort(s.begin(),s.end());\n        std::cout<<\"\
    n=\"<<n<<\" alphabet=\"<<sigma<<\" K=\"<<k<<\" picked=\"<<(picked==S::Method::dense?\"\
    dense\":\"sparse\")\n          <<\" dense_ref=\"<<d[2]<<\" ms adaptive=\"<<s[2]<<\"\
    \ ms ratio=\"<<d[2]/s[2]<<std::endl;\n    }\n}\n"
  dependsOn:
  - fast/string/WeightedCommonBlocks.hpp
  isVerificationFile: false
  path: benchmarks/weighted_common_blocks.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:26:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/weighted_common_blocks.cpp
layout: document
redirect_from:
- /library/benchmarks/weighted_common_blocks.cpp
- /library/benchmarks/weighted_common_blocks.cpp.html
title: benchmarks/weighted_common_blocks.cpp
---
