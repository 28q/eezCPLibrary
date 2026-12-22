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
    \ <array>\n#include <cstdlib>\n#include <iostream>\n#include <random>\n\nusing\
    \ S=eez::fast::OfflineSubarrayExtremaRanges;\nusing W=S::Value;\nusing I=S::Wide;\n\
    static std::vector<S::Result> brute(std::span<const W> a,\n                  \
    \                 std::span<const S::Query> qs,int k,int u){\n    std::vector<S::Result>\
    \ result;\n    for(auto [l,r]:qs){\n        S::Result one;\n        for(int i=l;i<r;++i){\n\
    \            W x=a[i],y=a[i];\n            for(int j=i;j<r && j-i<u;++j){\n  \
    \              x=std::min(x,a[j]); y=std::max(y,a[j]);\n                if(j-i+1>=k){one.sum_minimum+=x;one.sum_maximum+=y;}\n\
    \            }\n        }\n        result.push_back(one);\n    }\n    return result;\n\
    }\n\nstatic void check(std::span<const W> a,std::span<const S::Query> qs,int k,int\
    \ u){\n    const auto expected=brute(a,qs,k,u);\n    for(auto backend:{S::Backend::Automatic,S::Backend::Direct,S::Backend::Sweep}){\n\
    \        const auto got=S::solve(a,qs,{k,u,backend});\n        if(got!=expected)std::abort();\n\
    \        for(std::size_t i=0;i<got.size();++i)\n            if(got[i].sum_spread()!=expected[i].sum_maximum-expected[i].sum_minimum)\n\
    \                std::abort();\n    }\n}\n\nint main(){\n    constexpr W mn=std::numeric_limits<W>::min(),mx=std::numeric_limits<W>::max();\n\
    \    constexpr int imax=std::numeric_limits<int>::max();\n    int count=0;\n \
    \   for(int n=0,p=1;n<=6;++n,p*=3){\n        for(int mask=0;mask<p;++mask){\n\
    \            std::vector<W> a(n);\n            int code=mask;\n            for(W&\
    \ x:a){x=std::array<W,3>{mn,0,mx}[code%3];code/=3;}\n            std::vector<S::Query>\
    \ q;\n            for(int l=0;l<=n;++l)for(int r=l;r<=n;++r)q.push_back({l,r});\n\
    \            for(auto [k,u]:{std::pair{1,imax},{2,2},{2,5},{4,6},{imax,imax}}){\n\
    \                check(a,q,k,u);count+=static_cast<int>(q.size());\n         \
    \   }\n        }\n    }\n    std::mt19937_64 rng(221214);\n    for(int j=0;j<1900;++j){\n\
    \        int n=5+rng()%38,k=1+rng()%11,u=k+rng()%29;\n        std::vector<W> a(n);\n\
    \        for(W& x:a)x=j%7==0?(rng()%2?mn:mx):W(rng()%101)-50;\n        std::vector<S::Query>\
    \ q(1+rng()%38);\n        const int shape=j%4;\n        for(auto& [l,r]:q){\n\
    \            l=shape==1?2:rng()%(n+1);\n            r=shape==2?n-1:l+rng()%(n+1-l);\n\
    \            l=std::min(l,r);\n        }\n        check(a,q,k,u);check(a,q,1,imax);check(a,q,k,k);\n\
    \        count+=3*static_cast<int>(q.size());\n    }\n    // Dispatcher now takes\
    \ fixed-length, shared-left, shared-right,\n    // unrestricted clock, and bounded\
    \ general paths, in five big-width batches.\n    for(int mode=0;mode<5;++mode){\n\
    \        std::vector<W> a(900);\n        for(W& x:a)x=rng()%5==0?mn:rng()%7==0?mx:W(rng()%101)-50;\n\
    \        std::vector<S::Query> q(150);\n        for(auto& [l,r]:q){\n        \
    \    l=mode==1?23:19+int(rng()%130);\n            r=mode==2?838:670+int(rng()%145);\n\
    \        }\n        const int k=mode==0?11:mode==4?8:1,u=mode==0?11:mode==4?73:imax;\n\
    \        check(a,q,k,u);count+=static_cast<int>(q.size());\n    }\n    const std::vector<W>\
    \ constant(70000,mn);\n    const std::array<S::Query,1> q{{{0,70000}}};\n    const\
    \ auto got=S::solve(constant,q)[0];\n    if(got.sum_minimum!=I(mn)*70000*70001/2\
    \ || got.sum_maximum!=got.sum_minimum ||\n       got.sum_spread()!=0)std::abort();\n\
    \    const std::vector<W> a{2,-1,3};\n    for(const auto& invalid:std::array<S::Query,3>{S::Query{-1,0},S::Query{2,1},S::Query{0,4}}){\n\
    \        const std::array<S::Query,1> bad{invalid};\n        try{(void)S::solve(a,bad,{99,100});std::abort();}\n\
    \        catch(const std::out_of_range&){}\n    }\n    try{(void)S::solve(a,q,{0,0});std::abort();}catch(const\
    \ std::invalid_argument&){}\n    try{(void)S::solve(a,q,{3,2});std::abort();}catch(const\
    \ std::invalid_argument&){}\n    try{(void)S::solve({}, {}, {1,2,static_cast<S::Backend>(-1)});std::abort();}\n\
    \    catch(const std::invalid_argument&){}\n    std::cout<<count<<\" direct min/max/spread\
    \ oracle windows across all routes\\n\";\n}\n"
  dependsOn:
  - fast/data-structure/OfflineSubarrayExtremaRanges.hpp
  isVerificationFile: false
  path: tests/offline_subarray_extrema_ranges.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:57:12+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/offline_subarray_extrema_ranges.cpp
layout: document
redirect_from:
- /library/tests/offline_subarray_extrema_ranges.cpp
- /library/tests/offline_subarray_extrema_ranges.cpp.html
title: tests/offline_subarray_extrema_ranges.cpp
---
