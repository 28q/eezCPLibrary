---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/SuffixFrontRotationWalks.hpp
    title: "\u63A5\u5C3E\u8F9E\u3092\u5148\u982D\u306B\u79FB\u3059\u64CD\u4F5C\u3067\
      \u3061\u3087\u3046\u3069 K \u624B\u5F8C\u306B\u76EE\u6A19\u5217\u3092\u5F97\u308B\
      \u901A\u308A\u6570"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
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
    \ daily/algorithm/SuffixFrontRotationWalks.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/SuffixFrontRotationWalks.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <cstdint>\n#include <iostream>\n\
    #include <limits>\n#include <map>\n#include <string>\n#include <vector>\n\nusing\
    \ U=std::uint64_t;\nusing eez::daily::SuffixFrontRotationWalks;\nstatic std::string\
    \ step(const std::string& s,std::size_t d) {\n    return s.substr(s.size()-d)+s.substr(0,s.size()-d);\n\
    }\nstatic std::size_t exhaust(int n,int alphabet) {\n    int z=1;for(int i=0;i<n;++i)z*=alphabet;\n\
    \    std::vector<std::string> words;\n    for(int i=0;i<z;++i) {\n        int\
    \ id=i;std::string v(n,'a');for(char& c:v){c=static_cast<char>('a'+id%alphabet);id/=alphabet;}words.push_back(v);\n\
    \    }\n    std::size_t queries=0;\n    for(const auto& p:words){\n        std::array<std::map<std::string,U>,8>\
    \ labels;\n        labels[0][p]=1;\n        for(std::size_t k=1;k<labels.size();++k)for(auto&\
    \ [s,count]:labels[k-1]){\n            for(std::size_t d=1;d<s.size();++d)labels[k][step(s,d)]+=count;\n\
    \        }\n        for(const auto& q:words){\n            SuffixFrontRotationWalks\
    \ w(p,q);\n            std::optional<std::size_t> shortest;std::size_t offsets=0;\n\
    \            for(std::size_t d=0;d<std::max<std::size_t>(1,p.size());++d)if(step(p,d)==q){\n\
    \                if(!shortest)shortest=d;\n                ++offsets;\n      \
    \      }\n            assert(w.shortest_suffix()==shortest&&w.matching_offsets()==offsets);\n\
    \            for(std::size_t k=0;k<labels.size();++k){\n                const\
    \ U want=labels[k][q];assert(w.reachable_exactly(k)==(want!=0));\n           \
    \     for(U m : std::array<U,5>{1,2,6,1000000007,std::numeric_limits<U>::max()}){assert(w.ways_exactly(k,m)==want%m);}\n\
    \                ++queries;\n            }\n        }\n    }\n    return queries;\n\
    }\nint main(){\n    std::size_t queries=0;\n    for(int n=0;n<=6;++n)queries+=exhaust(n,2);\n\
    \    for(int n=1;n<=4;++n)queries+=exhaust(n,3);\n    const SuffixFrontRotationWalks\
    \ e1(std::string(\"abcd\"),std::string(\"cdab\")),e2(std::string(\"ababab\"),std::string(\"\
    ababab\"));\n    assert(e1.ways_exactly(2)==2&&e2.ways_exactly(1)==2);\n    const\
    \ SuffixFrontRotationWalks a(std::vector<int>{9,-5,10},std::vector<int>{9,-5,10});\n\
    \    const SuffixFrontRotationWalks b(std::vector<int>{9,-5,10},std::vector<int>{10,9,-5});\n\
    \    const U max=std::numeric_limits<U>::max();\n    // Independent closed count\
    \ for 3 offsets (computed with exact integer division before taking the modulus).\n\
    \    assert(a.ways_exactly(max,max)==3074457345618258602ULL&&b.ways_exactly(max,max)==3074457345618258603ULL);\n\
    \    assert(a.ways_exactly(max,max-1)==10922&&b.ways_exactly(max,max-1)==10923);\n\
    \    const SuffixFrontRotationWalks none(std::string(\"\"),std::string(\"a\"));\n\
    \    assert(!none.shortest_suffix()&&!none.reachable_exactly(0)&&none.ways_exactly(0,1)==0);\n\
    \    bool invalid=false;try{(void)none.ways_exactly(0,0);}catch(const std::invalid_argument&){invalid=true;}assert(invalid);\n\
    \    const std::string large(200000,'x');const SuffixFrontRotationWalks c(large,large);\n\
    \    assert(c.matching_offsets()==large.size()&&c.ways_exactly(max,max-1)==517815530107512547ULL);\n\
    \    std::cout<<queries<<\" literal-rotation target/depth oracles, five moduli\
    \ each, full uint64 and N=200000 passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/SuffixFrontRotationWalks.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: tests/daily_suffix_front_rotation_walks.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:17:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_suffix_front_rotation_walks.cpp
layout: document
redirect_from:
- /library/tests/daily_suffix_front_rotation_walks.cpp
- /library/tests/daily_suffix_front_rotation_walks.cpp.html
title: tests/daily_suffix_front_rotation_walks.cpp
---
