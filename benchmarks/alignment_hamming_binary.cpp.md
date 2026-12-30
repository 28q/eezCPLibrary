---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/PackedBinaryHamming.hpp
    title: "\u66F4\u65B0\u3067\u304D\u308B\u30D3\u30C3\u30C8\u5217\u306E\u533A\u9593\
      \u30CF\u30DF\u30F3\u30B0\u8DDD\u96E2"
  - icon: ':heavy_check_mark:'
    path: fast/convolution/ntt998.hpp
    title: "NTT \u3068\u591A\u9805\u5F0F\u7573\u307F\u8FBC\u307F\uFF08mod 998244353\uFF09"
  - icon: ':warning:'
    path: fast/string/AlignmentHammingProfile.hpp
    title: "\u5168\u4F4D\u7F6E\u306E\u30CF\u30DF\u30F3\u30B0\u8DDD\u96E2\uFF08\u51FA\
      \u73FE\u5BFE\u5217\u6319\uFF0B\u7573\u307F\u8FBC\u307F\uFF09"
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
    , line 400, in update\n    raise BundleErrorAt(path, i + 1, \"unable to process\
    \ #include in #if / #ifdef / #ifndef other than include guards\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/string/AlignmentHammingProfile.hpp: line 6: unable to process #include\
    \ in #if / #ifdef / #ifndef other than include guards\n"
  code: "#include \"../fast/string/AlignmentHammingProfile.hpp\"\n#include \"../daily/string/PackedBinaryHamming.hpp\"\
    \n#include <algorithm>\n#include <chrono>\n#include <cstdlib>\n#include <iostream>\n\
    #include <random>\n#include <string>\n#include <vector>\n\nusing Clock=std::chrono::steady_clock;\n\
    static double med(std::vector<double> t) { std::sort(t.begin(),t.end());return\
    \ t[t.size()/2]; }\nstatic auto ms(Clock::time_point t) { return std::chrono::duration<double,std::milli>(Clock::now()-t).count();\
    \ }\n\nstatic void bench(int n,int m,bool skew) {\n    std::mt19937 rng(631613);\n\
    \    std::string a(n,'0'),b(m,'0');\n    for(auto* z:{&a,&b}) for(char& x:*z)\
    \ if(rng()%(skew?24:2)==0) x='1';\n    std::vector<double> x,y;\n    eez::fast::AlignmentHammingStats\
    \ stats;\n    for(int i=0;i<5;++i) {\n        std::vector<int> p,r;\n        auto\
    \ fast=[&]{auto s=Clock::now();\n                      p=eez::fast::alignment_hamming_profile(a,b,&stats);x.push_back(ms(s));};\n\
    \        auto mixed=[&]{\n            auto start=Clock::now();\n            const\
    \ eez::daily::PackedBinaryHamming u(a),v(b);\n            r.resize(n-m+1);\n \
    \           for(int s=0;s<=n-m;++s) r[s]=int(u.distance(s,v,0,m));\n         \
    \   y.push_back(ms(start));\n        };\n        if(i&1) { fast();mixed(); } else\
    \ { mixed();fast(); }\n        if(p!=r) std::abort();\n    }\n    std::cout<<\"\
    binary n=\"<<n<<\" m=\"<<m<<\" skew=\"<<skew<<\" packed daily \"<<med(y)\n   \
    \          <<\" ms vs fast \"<<med(x)<<\" ms \"<<med(y)/med(x)<<\"x sparse=\"\
    <<stats.sparse_symbols\n             <<\" dense=\"<<stats.dense_symbols<<\" direct=\"\
    <<stats.direct<<\" homogeneous=\"<<stats.homogeneous<<'\\n';\n}\nint main() {\n\
    \    for(auto [n,m]:std::vector<std::pair<int,int>>{{1024,64},{32768,1024},{32768,12000},{100000,30000}})\n\
    \        for(bool s:{false,true}) bench(n,m,s);\n}\n"
  dependsOn:
  - fast/string/AlignmentHammingProfile.hpp
  - fast/convolution/ntt998.hpp
  - daily/string/PackedBinaryHamming.hpp
  isVerificationFile: false
  path: benchmarks/alignment_hamming_binary.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:15:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/alignment_hamming_binary.cpp
layout: document
redirect_from:
- /library/benchmarks/alignment_hamming_binary.cpp
- /library/benchmarks/alignment_hamming_binary.cpp.html
title: benchmarks/alignment_hamming_binary.cpp
---
