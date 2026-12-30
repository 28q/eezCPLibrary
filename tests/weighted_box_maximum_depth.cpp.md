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
  code: "#include \"fast/geometry/WeightedBoxMaximumDepth.hpp\"\n#include <cstdlib>\n\
    #include <iostream>\n#include <random>\n\nusing S=eez::fast::WeightedBoxMaximumDepth;\n\
    using W=S::Wide;\nusing I=S::Coordinate;\nstatic W at(std::span<const S::Box>\
    \ boxes,S::Point point){\n    W score=0;\n    for(const auto& b:boxes){\n    \
    \    bool found=true;\n        for(int d=0;d<3;++d)found &= b.lower[d]<=point[d]\
    \ && point[d]<b.upper[d];\n        if(found)score+=b.weight;\n    }\n    return\
    \ score;\n}\nstatic W brute(std::span<const S::Box> boxes){\n    std::array<std::vector<I>,3>\
    \ ends;\n    for(const auto& b:boxes)for(int d=0;d<3;++d)ends[d].push_back(b.lower[d]);\n\
    \    for(auto& a:ends){std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());}\n\
    \    // Starts suffice only for nonnegative inputs. Signed removals can\n    //\
    \ increase the score, so add upper endpoints independently.\n    for(const auto&\
    \ b:boxes)for(int d=0;d<3;++d)ends[d].push_back(b.upper[d]);\n    for(auto& a:ends){std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());}\n\
    \    W ans=0;\n    for(I x:ends[0])for(I y:ends[1])for(I z:ends[2])ans=std::max(ans,at(boxes,{x,y,z}));\n\
    \    return ans;\n}\nstatic void check(std::span<const S::Box> boxes,W target){\n\
    \    for(auto opt:{S::Options{}, S::Options{S::Backend::ActiveSections,0},\n \
    \       S::Options{S::Backend::Slabs,0},S::Options{S::Backend::Slabs,1},\n   \
    \     S::Options{S::Backend::Slabs,3},S::Options{S::Backend::Slabs,17}}){\n  \
    \      const auto ans=S::solve(boxes,opt);\n        if(ans.value!=target || at(boxes,ans.point)!=target)std::abort();\n\
    \        if(!target && ans.point!=S::Point{std::numeric_limits<I>::max(),0,0})\n\
    \            std::abort();\n    }\n}\nint main(){\n    constexpr I mn=std::numeric_limits<I>::min(),mx=std::numeric_limits<I>::max();\n\
    \    std::mt19937_64 gen(49539);\n    int tested=0;\n    for(int i=0;i<4500;++i){\n\
    \        std::vector<S::Box> boxes(gen()%13);\n        for(auto& b:boxes){\n \
    \           for(int d=0;d<3;++d){\n                const auto sample=[&]()->I{\n\
    \                    if(i%11==0 && gen()%2==0)return gen()%2?mn:mx;\n        \
    \            return I(gen()%9)-4;\n                };\n                b.lower[d]=sample();b.upper[d]=sample();\n\
    \                if(b.upper[d]<b.lower[d])std::swap(b.lower[d],b.upper[d]);\n\
    \            }\n            b.weight=i%9==0 && gen()%2==0?(gen()%2?mn:mx):I(gen()%45)-22;\n\
    \        }\n        const auto best=brute(boxes);\n        check(boxes,best);++tested;\n\
    \        if(i%9==0)for(int d=0;d<2;++d){\n            for(auto& b:boxes){\n  \
    \              std::rotate(b.lower.begin(),b.lower.begin()+1,b.lower.end());\n\
    \                std::rotate(b.upper.begin(),b.upper.begin()+1,b.upper.end());\n\
    \            }\n            check(boxes,best);++tested;\n        }\n    }\n  \
    \  for(auto boxes:{std::vector<S::Box>{},std::vector<S::Box>{{{mn,mn,mn},{mx,mx,mx},mn}},\n\
    \        std::vector<S::Box>{{{mn,mn,mn},{mx,mx,mx},mx},{{mn,mn,mn},{mx,mx,mx},mx}},\n\
    \        std::vector<S::Box>{{{-5,-5,-5},{0,5,5},2},{{0,-5,-5},{5,5,5},2}},\n\
    \        std::vector<S::Box>{{{-5,-5,-5},{5,5,5},10},{{-5,-5,-5},{0,5,5},-8}}}){\n\
    \        check(boxes,brute(boxes));++tested;\n    }\n    for(auto opt:{S::Options{},S::Options{S::Backend::ActiveSections,0},S::Options{S::Backend::Slabs,0}}){\n\
    \        const std::vector<S::Box> invalid{{{0,0,1},{0,0,0},0}};\n        try{(void)S::solve(invalid,opt);std::abort();}catch(const\
    \ std::invalid_argument&){}\n    }\n    try{(void)S::solve({}, {S::Backend::Slabs,-1});std::abort();}catch(const\
    \ std::invalid_argument&){}\n    std::vector<S::Box> identical(6000,{{mn,mn,mn},{mx,mx,mx},mx});\n\
    \    check(identical,W(mx)*6000);++tested;\n    std::cout<<6*tested<<\" exact\
    \ maxima and witnesses, all four slab/block choices + sections + auto\\n\";\n\
    }\n"
  dependsOn:
  - fast/geometry/WeightedBoxMaximumDepth.hpp
  isVerificationFile: false
  path: tests/weighted_box_maximum_depth.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:57:12+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/weighted_box_maximum_depth.cpp
layout: document
redirect_from:
- /library/tests/weighted_box_maximum_depth.cpp
- /library/tests/weighted_box_maximum_depth.cpp.html
title: tests/weighted_box_maximum_depth.cpp
---
