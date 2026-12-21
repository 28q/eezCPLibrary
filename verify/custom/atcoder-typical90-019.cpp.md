---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/dp/WeightedNoncrossingMatching.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u975E\u4EA4\u5DEE\u30DE\u30C3\u30C1\u30F3\u30B0"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://atcoder.jp/contests/typical90/tasks/typical90_s
  bundledCode: "#line 1 \"verify/custom/atcoder-typical90-019.cpp\"\n// Local sample\
    \ verifier for https://atcoder.jp/contests/typical90/tasks/typical90_s\n#line\
    \ 2 \"daily/dp/WeightedNoncrossingMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/WeightedNoncrossingMatching.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ntemplate<class T>\nstruct WeightedNoncrossingMatching {\n    T cost;\n  \
    \  std::vector<std::pair<std::size_t,std::size_t>> pairs;\n};\n\n// Weight returns\
    \ std::optional<T> for each pair i<j; nullopt forbids that pair.\ntemplate<class\
    \ T,class Weight,class Better=std::less<T>>\nstd::optional<WeightedNoncrossingMatching<T>>\
    \ weighted_noncrossing_matching(\n    std::size_t n,Weight weight,bool perfect,const\
    \ T& zero=T{0},Better better={}) {\n    using I=std::size_t;\n    if(n==std::numeric_limits<I>::max())\
    \ throw std::length_error(\"matching interval too long\");\n    if(perfect &&\
    \ n%2) return std::nullopt;\n    std::vector<std::vector<std::optional<T>>> cost(n,std::vector<std::optional<T>>(n));\n\
    \    for(I i=0;i<n;++i) for(I j=i+1;j<n;++j) cost[i][j]=weight(i,j);\n    std::vector<std::vector<std::optional<T>>>\
    \ dp(n+1,std::vector<std::optional<T>>(n+1));\n    std::vector<std::vector<I>>\
    \ pick(n+1,std::vector<I>(n+1,n));\n    for(I i=0;i<=n;++i) dp[i][i]=zero;\n \
    \   for(I len=1;len<=n;++len) {\n        if(perfect && len%2) continue;\n    \
    \    for(I l=0;l<=n-len;++l) {\n            const auto r=l+len;\n            if(!perfect)\
    \ dp[l][r]=dp[l+1][r];\n            for(auto j=l+1;j<r;j+=perfect?2:1) {\n   \
    \             if(!cost[l][j] || !dp[l+1][j] || !dp[j+1][r]) continue;\n      \
    \          const auto value=*cost[l][j]+*dp[l+1][j]+*dp[j+1][r];\n           \
    \     if(!dp[l][r] || better(value,*dp[l][r])) {\n                    dp[l][r]=value;pick[l][r]=j;\n\
    \                }\n            }\n        }\n    }\n    if(!dp[0][n]) return\
    \ std::nullopt;\n    WeightedNoncrossingMatching<T> out{*dp[0][n],{}};\n    std::vector<std::pair<I,I>>\
    \ pending{{0,n}};\n    while(!pending.empty()) {\n        const auto [l,r]=pending.back();\n\
    \        pending.pop_back();\n        if(l==r) continue;\n        const auto j=pick[l][r];\n\
    \        if(j==n) pending.push_back({l+1,r});\n        else {\n            out.pairs.push_back({l,j});\n\
    \            pending.push_back({j+1,r});\n            pending.push_back({l+1,j});\n\
    \        }\n    }\n    return out;\n}\n}  // namespace eez::daily\n#line 4 \"\
    verify/custom/atcoder-typical90-019.cpp\"\n#include <cstdlib>\n#include <iostream>\n\
    #line 8 \"verify/custom/atcoder-typical90-019.cpp\"\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::size_t n;\n    if(!(std::cin>>n)) return\
    \ 0;\n    std::vector<long long> a(2*n);\n    for(auto& x:a) std::cin>>x;\n  \
    \  const auto ans=eez::daily::weighted_noncrossing_matching<long long>(2*n,[&](auto\
    \ i,auto j) {\n        return std::optional<long long>(std::llabs(a[i]-a[j]));\n\
    \    },true);\n    std::cout<<ans->cost<<'\\n';\n}\n"
  code: "// Local sample verifier for https://atcoder.jp/contests/typical90/tasks/typical90_s\n\
    #include \"../../daily/dp/WeightedNoncrossingMatching.hpp\"\n#include <cstddef>\n\
    #include <cstdlib>\n#include <iostream>\n#include <optional>\n#include <vector>\n\
    \nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n;\n    if(!(std::cin>>n)) return 0;\n    std::vector<long long>\
    \ a(2*n);\n    for(auto& x:a) std::cin>>x;\n    const auto ans=eez::daily::weighted_noncrossing_matching<long\
    \ long>(2*n,[&](auto i,auto j) {\n        return std::optional<long long>(std::llabs(a[i]-a[j]));\n\
    \    },true);\n    std::cout<<ans->cost<<'\\n';\n}\n"
  dependsOn:
  - daily/dp/WeightedNoncrossingMatching.hpp
  isVerificationFile: false
  path: verify/custom/atcoder-typical90-019.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verify/custom/atcoder-typical90-019.cpp
layout: document
redirect_from:
- /library/verify/custom/atcoder-typical90-019.cpp
- /library/verify/custom/atcoder-typical90-019.cpp.html
title: verify/custom/atcoder-typical90-019.cpp
---
