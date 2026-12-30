---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/data-structure/SubarrayCoverageSpectrum.hpp
    title: "\u90E8\u5206\u914D\u5217\u306E\u51FA\u73FE\u56DE\u6570\u6761\u4EF6\u5225\
      \u306E\u500B\u6570\u30FB\u9577\u3055\u7D71\u8A08\u30FBMEX \u5206\u5E03"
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
    \ fast/data-structure/SubarrayCoverageSpectrum.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../fast/data-structure/SubarrayCoverageSpectrum.hpp\"\n#include\
    \ <chrono>\n#include <cstdlib>\n#include <iostream>\n#include <random>\n#include\
    \ <string_view>\nusing S=eez::fast::SubarrayCoverageSpectrum;\nusing I=S::I64;\n\
    using V=std::vector<I>;\n// Same all-bin output. Independent reference repeats\
    \ a two-pointer sweep for\n// each viable MEX threshold, with O(N) all-occurrences\
    \ shortcut (permutations).\nstatic V reference(const V& a) {\n    int n=int(a.size());\
    \ V hist(std::size_t(n)+1);\n    hist[0]=I(n)*(n+1)/2;\n    if(std::find(a.begin(),a.end(),0)==a.end())return\
    \ hist;\n    std::vector<int> freq(n),unique(n);\n    for(int i=0;i<n;++i)if(a[i]>=0\
    \ && a[i]<n){++freq[a[i]];unique[a[i]]=i;}\n    int m=0;\n    while(m<n && freq[m])++m;\n\
    \    bool permutation=std::all_of(freq.begin(),freq.begin()+m,[](int f){return\
    \ f==1;});\n    I prev=hist[0];int first=n,last=-1;\n    std::vector<int> seen(permutation?0:m);\n\
    \    for(int k=1;k<=m;++k){\n        I cur=0;\n        if(permutation){\n    \
    \        int p=unique[k-1];first=std::min(first,p);last=std::max(last,p);\n  \
    \          cur=I(first+1)*(n-last);\n        } else {\n            std::fill_n(seen.begin(),k,0);\n\
    \            int missing=k,r=0;\n            for(int l=0;l<n;++l){\n         \
    \       while(r<n && missing){\n                    I x=a[r++];if(0<=x && x<k\
    \ && !seen[x]++)--missing;\n                }\n                if(missing)break;\n\
    \                cur+=n-r+1;\n                I x=a[l];if(0<=x && x<k && !--seen[x])++missing;\n\
    \            }\n        }\n        hist[k-1]=prev-cur;prev=cur;\n    }\n    hist[m]=prev;\n\
    \    return hist;\n}\nstatic void bench(std::string_view name,const V& a){\n \
    \   std::vector<double> elapsed[2];\n    auto one=[&](bool fast) {\n        auto\
    \ t=std::chrono::steady_clock::now();\n        auto r=fast?S::mex_histogram(a):reference(a);\n\
    \        elapsed[fast].push_back(std::chrono::duration<double,std::milli>(\n \
    \           std::chrono::steady_clock::now()-t).count());\n        return r;\n\
    \    };\n    for(int i=0;i<5;++i){auto x=one(i%2==0);auto y=one(i%2!=0);if(x!=y)std::abort();}\n\
    \    std::sort(elapsed[0].begin(),elapsed[0].end());std::sort(elapsed[1].begin(),elapsed[1].end());\n\
    \    std::cout<<name<<\" N=\"<<a.size()<<\" sliding=\"<<elapsed[0][2]<<\" ms spectrum=\"\
    <<elapsed[1][2]\n             <<\" ms ratio=\"<<elapsed[0][2]/elapsed[1][2]<<std::endl;\n\
    }\nint main(){\n    std::mt19937 gen(2026122212);\n    V a(36000);\n    for(int\
    \ i=0;i<int(a.size());++i)a[i]=i/3;\n    std::shuffle(a.begin(),a.end(),gen);bench(\"\
    three-copies-shuffled\",a);\n    for(int i=0;i<int(a.size());++i)a[i]=i%64;\n\
    \    std::shuffle(a.begin(),a.end(),gen);bench(\"64-labels\",a);\n    a.resize(200000);\n\
    \    std::iota(a.begin(),a.end(),0);\n    std::shuffle(a.begin(),a.end(),gen);bench(\"\
    permutation\",a);\n    for(auto& v:a)v=1+gen()%40;\n    bench(\"mex-zero\",a);\n\
    \    for(auto& v:a)v=gen()%2?0:13;\n    bench(\"mex-one\",a);\n}\n"
  dependsOn:
  - fast/data-structure/SubarrayCoverageSpectrum.hpp
  isVerificationFile: false
  path: benchmarks/subarray_coverage_spectrum.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:44:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/subarray_coverage_spectrum.cpp
layout: document
redirect_from:
- /library/benchmarks/subarray_coverage_spectrum.cpp
- /library/benchmarks/subarray_coverage_spectrum.cpp.html
title: benchmarks/subarray_coverage_spectrum.cpp
---
