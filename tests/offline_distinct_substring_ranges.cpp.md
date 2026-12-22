---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/OfflineDistinctCount.hpp
    title: "\u9759\u7684\u533A\u9593\u306E\u7570\u306A\u308B\u5024\u306E\u500B\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  - icon: ':warning:'
    path: fast/string/OfflineDistinctSubstringRanges.hpp
    title: "\u5404\u4F4D\u7F6E\u533A\u9593\u306B\u73FE\u308C\u308B\u7570\u306A\u308B\
      \u90E8\u5206\u6587\u5B57\u5217\u306E\u500B\u6570\u3068\u9577\u3055\u306E\u548C"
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
    \ fast/string/OfflineDistinctSubstringRanges.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../fast/string/OfflineDistinctSubstringRanges.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <map>\n#include <random>\n#include\
    \ <set>\nusing S=eez::fast::OfflineDistinctSubstringRanges;\nusing Q=std::vector<S::Query>;using\
    \ I=std::int64_t;using W=__int128_t;\ntemplate<class T> concept SymbolSpan = requires(std::span<const\
    \ T> a,std::span<const S::Query> q){\n    S::solve(a,q);\n    S::solve(a,q,S::Options{});\n\
    };\nstatic_assert(SymbolSpan<std::uint64_t>);\nstatic_assert(!SymbolSpan<__int128_t>\
    \ && !SymbolSpan<__uint128_t>);\ntemplate<class T> static S::Result brute(const\
    \ std::vector<T>& a,S::Query q,S::Options o){\n    std::set<std::vector<T>> unique;\n\
    \    for(int l=q.l;l<q.r;++l)for(int r=l+o.min_length;r<=q.r && r-l<=o.max_length;++r)\n\
    \        unique.emplace(a.begin()+l,a.begin()+r);\n    W len=0;for(const auto&\
    \ x:unique)len+=x.size();\n    return {I(unique.size()),o.sum_lengths?len:0};\n\
    }\ntemplate<class T> static S::Result trie(const std::vector<T>& a,S::Query q,S::Options\
    \ o){\n    std::vector<std::map<T,int>> t(1);S::Result ret;\n    for(int l=q.l;l<q.r;++l){\n\
    \        int v=0;\n        for(int r=l;r<q.r && r-l<o.max_length;++r){\n     \
    \       int candidate=int(t.size());\n            auto [it,new_]=t[v].emplace(a[r],candidate);\n\
    \            v=it->second;\n            if(new_){\n                t.emplace_back();\n\
    \                const int len=r-l+1;\n                if(len>=o.min_length){++ret.count;if(o.sum_lengths)ret.total_length+=len;}\n\
    \            }\n        }\n    }\n    return ret;\n}\ntemplate<class T> static\
    \ void check(const std::vector<T>& a,const Q& q,S::Options o,bool medium=false){\n\
    \    auto res=S::solve(std::span<const T>(a),q,o);\n    for(std::size_t i=0;i<q.size();++i)\n\
    \        assert(res[i]==(medium?trie(a,q[i],o):brute(a,q[i],o)));\n}\nstatic S::Result\
    \ periodic(int w,int lo,int hi){\n    S::Result r;\n    int full=std::min(w-2,hi);\n\
    \    if(lo<=full){\n        r.count=I(full-lo+1)*3;\n        r.total_length=(W(lo)+full)*(full-lo+1)*3/2;\n\
    \    }\n    if(w-1>=lo && w-1<=hi){r.count+=2;r.total_length+=2*W(w-1);}\n   \
    \ if(w>=lo && w<=hi){++r.count;r.total_length+=w;}\n    return r;\n}\nint main(){\n\
    \    std::mt19937_64 gen(552769761);\n    for(int n=0;n<=8;++n)for(int k=0;k<(1<<n);++k){\n\
    \        std::vector<int> a(n);for(int i=0;i<n;++i)a[i]=(k>>i)&1;\n        Q q;for(int\
    \ l=0;l<=n;++l)for(int r=l;r<=n;++r)q.push_back({l,r});\n        check(a,q,{1,n+1});check(a,q,{2,n+2,false});\n\
    \    }\n    for(int t=0;t<1700;++t){\n        int n=gen()%23,m=1+gen()%11;\n \
    \       std::vector<I>a(n);Q q(10+gen()%38);\n        I off=t%7==0?INT64_MIN:t%9==0?INT64_MAX-97:-2;\n\
    \        for(auto& x:a)x=off+I(gen()%m);\n        for(auto& x:q){x.l=gen()%(n+1);x.r=x.l+gen()%(n+1-x.l);}\n\
    \        int k=1+gen()%7;check(a,q,{k,k+int(gen()%17),t%5!=0});\n    }\n    for(int\
    \ t=0;t<15;++t){\n        const int n=110;\n        std::vector<std::uint64_t>a(n);Q\
    \ q;\n        for(int j=0;j<n;++j)a[j]=t%2?gen()%7:gen();\n        if(t%5==0){a[0]=UINT64_MAX;a[9]=0;}\n\
    \        for(int i=0;i<181;++i)q.push_back({i%41,61+(i*23)%50});\n        check(a,q,t%7==0?S::Options{1,1}:t%5==0?S::Options{11,11}:S::Options{2,95,t%3!=0},true);\n\
    \    }\n    {\n        Q q{ {1,2},{1,5},{1,2},{1,5},{0,3} };\n        auto ans=S::solve(\"\
    aabaa\",q);\n        const int expected[]{1,8,1,8,5};\n        for(int i=0;i<5;++i)assert(ans[i].count==expected[i]);\n\
    \        Q bytes{ {0,5},{1,4},{2,2} };\n        std::string_view str(\"\\xff\\\
    0\" \"a\\xff\\0\",5);\n        std::vector<int> raw{255,0,97,255,0};\n       \
    \ assert(S::solve(str,bytes)==S::solve(std::span<const int>(raw),bytes));\n  \
    \  }\n    {\n        int n=18000;std::string s(n,'a');Q q(n);\n        for(int\
    \ i=0;i<n;++i){s[i]=char('a'+i%3);q[i].l=gen()%(n-1400);q[i].r=q[i].l+1400+gen()%(n-q[i].l-1399);}\n\
    \        const int low=7,hi=12000;\n        auto r=S::solve(s,q,{low,hi});\n \
    \       for(int i=0;i<n;++i)assert(r[i]==periodic(q[i].r-q[i].l,low,hi));\n  \
    \  }\n    bool caught=false;\n    try{(void)S::solve(\"a\",Q{ {1,0} });}catch(const\
    \ std::out_of_range&){caught=true;}\n    assert(caught);caught=false;\n    try{(void)S::solve(\"\
    a\",Q{}, {2,1});}catch(const std::invalid_argument&){caught=true;}\n    assert(caught);caught=false;\n\
    \    try{(void)S::solve(\"abc\",Q{ {0,3} },{1,3,false,1});}catch(const std::length_error&){caught=true;}\n\
    \    assert(caught);\n    std::cout<<\"1022 exhaustive, 1700 signed and 15 HLD/fixed-length\
    \ batch oracles, official sample and 18k periodic controls passed\\n\";\n}\n"
  dependsOn:
  - fast/string/OfflineDistinctSubstringRanges.hpp
  - daily/data-structure/OfflineDistinctCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: tests/offline_distinct_substring_ranges.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:29:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/offline_distinct_substring_ranges.cpp
layout: document
redirect_from:
- /library/tests/offline_distinct_substring_ranges.cpp
- /library/tests/offline_distinct_substring_ranges.cpp.html
title: tests/offline_distinct_substring_ranges.cpp
---
