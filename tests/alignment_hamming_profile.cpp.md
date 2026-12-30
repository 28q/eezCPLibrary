---
data:
  _extendedDependsOn:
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
  code: "#include \"../fast/string/AlignmentHammingProfile.hpp\"\n#include <cassert>\n\
    #include <limits>\n#include <random>\nusing eez::fast::alignment_hamming_profile;\n\
    using eez::fast::AlignmentHammingStats;\ntemplate<class A> static std::vector<int>\
    \ brute(const A& t,const A& p) {\n    std::vector<int> ans;\n    for(std::size_t\
    \ s=0;s+p.size()<=t.size();++s) {\n        int d=0;\n        for(std::size_t j=0;j<p.size();++j)\
    \ d+=t[s+j]!=p[j];\n        ans.push_back(d);\n    }\n    return ans;\n}\nint\
    \ main() {\n    assert(alignment_hamming_profile(\"\",\"\")==std::vector<int>({0}));\n\
    \    assert(alignment_hamming_profile(\"a\",\"bbb\").empty());\n    assert(alignment_hamming_profile(\"\
    abc\",\"\")==std::vector<int>({0,0,0,0}));\n    for(int n=0;n<=7;++n) for(int\
    \ m=0;m<=5;++m) {\n        for(int a=0;a<(1<<n);++a) for(int b=0;b<(1<<m);++b)\
    \ {\n            std::vector<int> t(n),p(m);\n            for(int i=0;i<n;++i)t[i]=(a>>i)&1;\n\
    \            for(int i=0;i<m;++i)p[i]=(b>>i)&1;\n            assert(alignment_hamming_profile(t,p)==brute(t,p));\n\
    \        }\n    }\n    std::mt19937_64 rng(5501);\n    for(int test=0;test<220;++test)\
    \ {\n        const int n=96+rng()%115,m=25+rng()%70;\n        std::vector<std::int64_t>\
    \ t(n),p(m);\n        const int size=1+rng()%24;\n        for(auto* v:{&t,&p})\
    \ for(auto& x:*v) {\n            auto id=rng()%size;\n            x=id==0?INT64_MIN:id==1?INT64_MAX:std::int64_t(id*847568907ULL);\n\
    \        }\n        assert(alignment_hamming_profile(t,p)==brute(t,p));\n    }\n\
    \    AlignmentHammingStats st;\n    std::vector<unsigned char> tm(4093),pm(1802);\n\
    \    for(auto* v:{&tm,&pm}) for(auto& x:*v)\n        x=rng()%8<6?0:1+rng()%215;\n\
    \    assert(alignment_hamming_profile(tm,pm,&st)==brute(tm,pm));\n    assert(st.sparse_symbols>0\
    \ && st.dense_symbols>0 && !st.direct);\n    std::fill(pm.begin(),pm.end(),0);\n\
    \    assert(alignment_hamming_profile(tm,pm,&st)==brute(tm,pm));\n    assert(st.homogeneous);\n\
    \    // All equal at all positions; the caller-visible string can contain NUL.\n\
    \    std::string z(311,'\\0'); assert(alignment_hamming_profile(z,z,&st)==std::vector<int>({0}));\n\
    \    assert(st.direct);\n    std::vector<std::uint64_t> t(420),p(195);\n    for(auto*\
    \ v:{&t,&p}) for(auto& x:*v) x=(rng()&7)==0?UINT64_MAX:rng()%219;\n    assert(alignment_hamming_profile(std::span{t},std::span{p})==brute(t,p));\n\
    }\n"
  dependsOn:
  - fast/string/AlignmentHammingProfile.hpp
  - fast/convolution/ntt998.hpp
  isVerificationFile: false
  path: tests/alignment_hamming_profile.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:15:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/alignment_hamming_profile.cpp
layout: document
redirect_from:
- /library/tests/alignment_hamming_profile.cpp
- /library/tests/alignment_hamming_profile.cpp.html
title: tests/alignment_hamming_profile.cpp
---
