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
  code: "#include \"../fast/string/AlignmentHammingProfile.hpp\"\n#include <chrono>\n\
    #include <cstdint>\n#include <iostream>\n#include <random>\nusing namespace std::chrono;\n\
    template<class T> static std::vector<int> brute(const std::vector<T>& a,const\
    \ std::vector<T>& b) {\n    std::vector<int> d(a.size()-b.size()+1);\n    for(std::size_t\
    \ s=0;s<d.size();++s){\n        int k=0;\n        for(std::size_t j=0;j<b.size();++j)k+=a[s+j]!=b[j];\n\
    \        d[s]=k;\n    }\n    return d;\n}\ntemplate<class T> static void bench(const\
    \ char* label,int n,int m,int sigma,int mode) {\n    std::vector<T> a(n),b(m);\n\
    \    std::mt19937_64 rng(562913);\n    for(auto* v:{&a,&b}) for(auto& x:*v) {\n\
    \        auto id=rng()%sigma;\n        if(mode==1 && rng()%3) id=0;\n        x=T(mode==2\
    \ ? id*776627903u : id);\n    }\n    std::uint64_t check=0;\n    std::vector<double>\
    \ oft,ref;\n    eez::fast::AlignmentHammingStats st;\n    for(int it=0;it<5;++it)\
    \ {\n        std::vector<int> f,r;\n        auto time=[](auto&& fn){auto s=steady_clock::now();fn();return\
    \ duration<double,std::milli>(steady_clock::now()-s).count();};\n        auto\
    \ fast=[&]{oft.push_back(time([&]{f=eez::fast::alignment_hamming_profile(a,b,&st);}));};\n\
    \        auto slow=[&]{ref.push_back(time([&]{r=brute(a,b);}));};\n        if(it%2)\
    \ {fast();slow();} else {slow();fast();}\n        if(f!=r) throw std::runtime_error(\"\
    oracle mismatch\");\n        for(auto z:f)check+=z;\n    }\n    std::sort(oft.begin(),oft.end());std::sort(ref.begin(),ref.end());\n\
    \    std::cout<<label<<\" n=\"<<n<<\" m=\"<<m<<\" direct-ms=\"<<ref[2]<<\" profile-ms=\"\
    <<oft[2]\n        <<\" ratio=\"<<ref[2]/oft[2]<<\" sparse=\"<<st.sparse_symbols<<\"\
    \ dense=\"<<st.dense_symbols\n        <<\" direct=\"<<st.direct<<\" checksum=\"\
    <<check<<'\\n';\n}\nint main() {\n    bench<unsigned char>(\"small\",64,17,4,0);\n\
    \    bench<unsigned char>(\"dna\",32768,12000,4,0);\n    bench<unsigned char>(\"\
    mid alphabet\",24000,6000,32,0);\n    bench<std::int64_t>(\"sparse-wide\",24000,9500,10000,2);\n\
    \    bench<std::int64_t>(\"mixed-heavy\",20480,7200,500,1);\n    bench<unsigned\
    \ char>(\"two shifts\",12000,11999,4,0);\n    bench<unsigned char>(\"homogeneous\"\
    ,24000,8000,1,0);\n}\n"
  dependsOn:
  - fast/string/AlignmentHammingProfile.hpp
  - fast/convolution/ntt998.hpp
  isVerificationFile: false
  path: benchmarks/alignment_hamming_profile.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:15:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/alignment_hamming_profile.cpp
layout: document
redirect_from:
- /library/benchmarks/alignment_hamming_profile.cpp
- /library/benchmarks/alignment_hamming_profile.cpp.html
title: benchmarks/alignment_hamming_profile.cpp
---
