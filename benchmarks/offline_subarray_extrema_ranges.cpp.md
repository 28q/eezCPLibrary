---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/data-structure/OfflineSubarrayExtremaRanges.hpp
    title: "\u533A\u9593\u5185\u306E\u90E8\u5206\u914D\u5217\u306E\u6700\u5C0F\u5024\
      \u548C\u30FB\u6700\u5927\u5024\u548C"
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
    \ fast/data-structure/OfflineSubarrayExtremaRanges.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"fast/data-structure/OfflineSubarrayExtremaRanges.hpp\"\n#include\
    \ <chrono>\n#include <cstdlib>\n#include <iostream>\n#include <random>\n#include\
    \ <tuple>\n\nusing S=eez::fast::OfflineSubarrayExtremaRanges;\nint main(){\n \
    \   std::mt19937_64 rng(221214);\n    for(auto [n,q,shape,k,u]:std::vector<std::tuple<int,int,int,int,int>>{\n\
    \        {24000,5200,0,12,950}, {24000,5200,0,1,24000}, {24000,5200,1,1,24000},\n\
    \        {24000,5200,0,11,11}, {60000,3300,2,1,60000}, {24000,4,0,1,24000}}){\n\
    \        std::vector<S::Value> a(n);\n        for(auto& x:a)x=S::Value(rng()%200001)-100000;\n\
    \        std::vector<S::Query> queries(q);\n        for(auto& [l,r]:queries){\n\
    \            l=rng()%(n/2);\n            r=shape==2?n:shape==1?l+1+int(rng()%12):l+n/3+int(rng()%(n/8));\n\
    \        }\n        std::array<std::array<double,3>,2> ms{};\n        for(int\
    \ trial=0;trial<3;++trial){\n            std::array<std::vector<S::Result>,2>\
    \ result;\n            for(int i=0;i<2;++i){\n                const int j=(trial+i)%2;\n\
    \                const auto now=std::chrono::steady_clock::now();\n          \
    \      result[j]=S::solve(a,queries,{k,u,j?S::Backend::Automatic:S::Backend::Direct});\n\
    \                ms[j][trial]=std::chrono::duration<double,std::milli>(\n    \
    \                std::chrono::steady_clock::now()-now).count();\n            }\n\
    \            if(result[0]!=result[1])std::abort();\n        }\n        for(auto&\
    \ v:ms)std::sort(v.begin(),v.end());\n        std::cout<<n<<\" / \"<<q<<\" shape=\"\
    <<shape<<\" \"<<k<<\"..\"<<u\n                 <<\" direct/auto median ms \"<<ms[0][1]<<\"\
    \ \"<<ms[1][1]<<'\\n';\n    }\n}\n"
  dependsOn:
  - fast/data-structure/OfflineSubarrayExtremaRanges.hpp
  isVerificationFile: false
  path: benchmarks/offline_subarray_extrema_ranges.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:57:12+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/offline_subarray_extrema_ranges.cpp
layout: document
redirect_from:
- /library/benchmarks/offline_subarray_extrema_ranges.cpp
- /library/benchmarks/offline_subarray_extrema_ranges.cpp.html
title: benchmarks/offline_subarray_extrema_ranges.cpp
---
