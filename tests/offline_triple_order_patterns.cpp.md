---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/data-structure/OfflineTripleOrderPatterns.hpp
    title: "\u533A\u9593\u5185\u306E\u6DFB\u5B57\u4E09\u3064\u7D44\u306E6\u7A2E\u985E\
      \u306E\u72ED\u7FA9\u5927\u5C0F\u9806\u5E8F\u30D1\u30BF\u30FC\u30F3\u6570"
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
    \ fast/data-structure/OfflineTripleOrderPatterns.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../fast/data-structure/OfflineTripleOrderPatterns.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <random>\nusing S=eez::fast::OfflineTripleOrderPatterns;\n\
    using W=S::Wide; using I=std::int64_t; using Q=std::vector<S::Query>;\nusing M=S::Method;using\
    \ R=std::vector<S::Counts>;\ntemplate<class T> static R brute(const std::vector<T>&\
    \ a,const Q& q){\n    R ans(q.size());\n    for(std::size_t x=0;x<q.size();++x){\n\
    \        auto [l,r]=q[x];\n        for(int i=l;i<r;++i)for(int j=i+1;j<r;++j)for(int\
    \ k=j+1;k<r;++k){\n            if(a[i]==a[j] || a[j]==a[k] || a[i]==a[k])continue;\n\
    \            std::array<int,3> perm{};\n            const T v[3]{a[i],a[j],a[k]};\n\
    \            for(int p=0;p<3;++p)for(int z=0;z<3;++z)perm[p]+=v[z]<v[p];\n   \
    \         auto p=perm[0]*2+(perm[1]>perm[2]);\n            ++ans[x][p];\n    \
    \    }\n    }\n    return ans;\n}\ntemplate<class T> static void check(const std::vector<T>&\
    \ a,const Q& q){\n    const auto want=brute(a,q);\n    for(auto m:{M::automatic,M::direct,M::mo})\n\
    \        assert(S::solve(std::span<const T>(a),q,m)==want);\n}\ntemplate<class\
    \ T> concept FitsWidth=requires(std::span<const T> s,std::span<const S::Query>\
    \ q){ S::solve(s,q); };\nstatic_assert(FitsWidth<std::uint64_t> && !FitsWidth<__int128_t>\
    \ && !FitsWidth<__uint128_t>);\nint main(){\n    check(std::vector<I>{0,1,0},Q{\
    \ {0,3} });\n    check(std::vector<I>{INT64_MIN,INT64_MAX,0,INT64_MIN},Q{ {0,4},{0,3},{1,4}\
    \ });\n    check(std::vector<std::uint64_t>{UINT64_MAX,0,7,8,UINT64_MAX},Q{ {0,5},{1,4}\
    \ });\n    for(int n=0,p=1;n<=7;++n,p*=3){\n        Q q;for(int l=0;l<=n;++l)for(int\
    \ r=l;r<=n;++r)q.push_back({l,r});\n        for(int t=0;t<p;++t){\n          \
    \  int x=t;std::vector<int>a(n);\n            for(auto& y:a){y=x%3;x/=3;}\n  \
    \          check(a,q);\n        }\n    }\n    std::mt19937_64 gen(5809371);\n\
    \    for(int t=0;t<1600;++t){\n        int n=gen()%67,sigma=1+gen()%37;\n    \
    \    std::vector<I>a(n);\n        for(auto& x:a)x=I(gen()%sigma)-20;\n       \
    \ if(!a.empty() && t%6==0){a[0]=INT64_MIN;a.back()=INT64_MAX;}\n        if(t%8==0)std::sort(a.begin(),a.end());\n\
    \        if(t%11==0)std::sort(a.rbegin(),a.rend());\n        Q q(12+gen()%57);\n\
    \        for(auto& x:q){x.l=gen()%(n+1);x.r=x.l+gen()%(n-x.l+1);}\n        check(a,q);\n\
    \    }\n    {\n        const int n=4'000'000;\n        std::vector<int> a(n);std::iota(a.begin(),a.end(),0);\n\
    \        auto b=S::solve(std::span<const int>(a),Q{ {0,n}, {2,n-1}, {0,0} });\n\
    \        assert(b[0][0]==W(n)*(n-1)*(n-2)/6 && b[0][0]>INT64_MAX);\n        assert(b[1][0]==W(n-3)*(n-4)*(n-5)/6\
    \ && b[2]==S::Counts{});\n    }\n    bool bad=false;try{(void)S::solve(std::span<const\
    \ int>(),Q{ {0,1} });}\n        catch(const std::out_of_range&){bad=true;}\n \
    \   assert(bad);bad=false;\n    try{(void)S::solve(std::span<const int>(),Q{},static_cast<M>(99));}\n\
    \        catch(const std::invalid_argument&){bad=true;}\n    assert(bad);\n  \
    \  std::cout<<\"3280 exhaustive and 1600 signed batches, all six exact bins through\
    \ three routes, >i64 monotone control passed\\n\";\n}\n"
  dependsOn:
  - fast/data-structure/OfflineTripleOrderPatterns.hpp
  isVerificationFile: false
  path: tests/offline_triple_order_patterns.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:43:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/offline_triple_order_patterns.cpp
layout: document
redirect_from:
- /library/tests/offline_triple_order_patterns.cpp
- /library/tests/offline_triple_order_patterns.cpp.html
title: tests/offline_triple_order_patterns.cpp
---
