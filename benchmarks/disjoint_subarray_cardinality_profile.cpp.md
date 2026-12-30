---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/dp/DisjointSubarrayCardinalityProfile.hpp
    title: "\u4E92\u3044\u306B\u7D20\u306A\u90E8\u5206\u914D\u5217\u3092\u3061\u3087\
      \u3046\u3069 k \u500B\u9078\u3076\u6700\u5927\u548C\uFF08\u5168 k\uFF09"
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
    \ fast/dp/DisjointSubarrayCardinalityProfile.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../fast/dp/DisjointSubarrayCardinalityProfile.hpp\"\n#include\
    \ <chrono>\n#include <cstdlib>\n#include <iostream>\n#include <random>\n#include\
    \ <string_view>\nusing S=eez::fast::DisjointSubarrayCardinalityProfile;\nusing\
    \ I=S::I64;using W=S::Wide;using V=std::vector<I>;\nstatic std::vector<W> rolling(const\
    \ V& a,int limit){\n    int n=int(a.size());\n    std::vector<W> prev(n+1),cur(n+1),out(limit+1);\n\
    \    for(int k=1;k<=limit;++k){\n        W end=-(W(1)<<120);cur[k-1]=end;\n  \
    \      for(int i=k;i<=n;++i){\n            end=std::max(end,prev[i-1])+a[i-1];cur[i]=std::max(cur[i-1],end);\n\
    \        }\n        out[k]=cur[n];prev.swap(cur);\n    }\n    return out;\n}\n\
    static void compare(std::string_view name,const V& a,int limit){\n    std::vector<double>\
    \ samples[3];\n    auto run=[&](int path){\n        auto begin=std::chrono::steady_clock::now();\n\
    \        std::vector<W> out;\n        if(path==0)out=rolling(a,limit);\n     \
    \   else{\n            const S s(a,path==2);\n            auto all=s.exact_scores();\n\
    \            out.assign(all.begin(),all.begin()+limit+1);\n        }\n       \
    \ samples[path].push_back(std::chrono::duration<double,std::milli>(\n        \
    \    std::chrono::steady_clock::now()-begin).count());\n        return out;\n\
    \    };\n    for(int t=0;t<5;++t){\n        std::vector<W> base;\n        for(int\
    \ j=0;j<3;++j){\n            auto x=run((t+j)%3);\n            if(j==0)base=std::move(x);else\
    \ if(x!=base)std::abort();\n        }\n    }\n    for(auto& x:samples)std::sort(x.begin(),x.end());\n\
    \    std::cout<<name<<\" N=\"<<a.size()<<\" requested_through=\"<<limit\n    \
    \    <<\" dp=\"<<samples[0][2]<<\" ms profile(no plans)=\"<<samples[1][2]\n  \
    \      <<\" ms profile(plans)=\"<<samples[2][2]<<\" ms\\n\";\n}\nint main(){\n\
    \    std::mt19937 rng(601969);\n    auto sample=[&](int n){V a(n);for(auto& x:a)x=int(rng()%401)-200;return\
    \ a;};\n    compare(\"full\",sample(12000),12000);\n    compare(\"broad-counts\"\
    ,sample(25000),2000);\n    compare(\"few-counts\",sample(65000),3);\n    V a(16000);for(std::size_t\
    \ i=0;i<a.size();++i)a[i]=i%2?-1:1;\n    compare(\"alternating-full\",a,int(a.size()));\n\
    }\n"
  dependsOn:
  - fast/dp/DisjointSubarrayCardinalityProfile.hpp
  isVerificationFile: false
  path: benchmarks/disjoint_subarray_cardinality_profile.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:56:27+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/disjoint_subarray_cardinality_profile.cpp
layout: document
redirect_from:
- /library/benchmarks/disjoint_subarray_cardinality_profile.cpp
- /library/benchmarks/disjoint_subarray_cardinality_profile.cpp.html
title: benchmarks/disjoint_subarray_cardinality_profile.cpp
---
