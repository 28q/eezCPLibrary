---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/geometry/WeightedBoxMaximumDepth.hpp
    title: "3\u6B21\u5143\u8EF8\u5E73\u884C\u76F4\u65B9\u4F53\u306E\u88AB\u8986\u91CD\
      \u307F\u548C\u306E\u6700\u5927\u5024"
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
    \ fast/geometry/WeightedBoxMaximumDepth.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"fast/geometry/WeightedBoxMaximumDepth.hpp\"\n#include <chrono>\n\
    #include <cstdlib>\n#include <iostream>\n#include <random>\n\nusing S=eez::fast::WeightedBoxMaximumDepth;\n\
    int main(){\n    std::mt19937_64 g(482442);\n    for(auto [n,mode]:{std::pair{750,0},{1300,0},{2300,0},{2000,1},{2000,2},{2000,3},{160,0}}){\n\
    \        std::vector<S::Box> b(n);\n        for(auto& a:b){\n            for(int\
    \ d=0;d<3;++d){\n                S::Coordinate span=mode==0?35000:mode==1?5000:mode==2?9:150;\n\
    \                S::Coordinate first=g()%50000;\n                if(mode==1 &&\
    \ d==2){first=0;span=1;}\n                if(mode==3 && d==1){first=g()%130;span=40;}\n\
    \                a.lower[d]=first;\n                a.upper[d]=first+span+g()%std::max<S::Coordinate>(1,span/2);\n\
    \            }\n            a.weight=S::Coordinate(g()%65)-20;\n        }\n  \
    \      std::array<std::array<double,3>,3> times{};\n        for(int i=0;i<3;++i){\n\
    \            std::array<S::Wide,3> values{};\n            for(int j=0;j<3;++j){\n\
    \                const int k=(i+j)%3;\n                const auto mode_=std::array{S::Backend::ActiveSections,S::Backend::Slabs,S::Backend::Automatic}[k];\n\
    \                const auto from=std::chrono::steady_clock::now();\n         \
    \       const auto p=S::solve(b,{mode_,0});\n                times[k][i]=std::chrono::duration<double,std::milli>(\n\
    \                    std::chrono::steady_clock::now()-from).count();\n       \
    \         S::Wide score=0;\n                for(const auto& a:b){\n          \
    \          bool inside=true;\n                    for(int d=0;d<3;++d)inside &=\
    \ a.lower[d]<=p.point[d] && p.point[d]<a.upper[d];\n                    if(inside)score+=a.weight;\n\
    \                }\n                if(score!=p.value)std::abort();\n        \
    \        values[k]=p.value;\n            }\n            if(values[0]!=values[1]||values[0]!=values[2])std::abort();\n\
    \        }\n        for(auto& a:times)std::sort(a.begin(),a.end());\n        std::cout<<n<<\"\
    \ shape \"<<mode<<\" sections/slabs/auto ms \"\n                 <<times[0][1]<<\"\
    \ \"<<times[1][1]<<\" \"<<times[2][1]<<'\\n'<<std::flush;\n    }\n}\n"
  dependsOn:
  - fast/geometry/WeightedBoxMaximumDepth.hpp
  isVerificationFile: false
  path: benchmarks/weighted_box_maximum_depth.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:57:12+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/weighted_box_maximum_depth.cpp
layout: document
redirect_from:
- /library/benchmarks/weighted_box_maximum_depth.cpp
- /library/benchmarks/weighted_box_maximum_depth.cpp.html
title: benchmarks/weighted_box_maximum_depth.cpp
---
