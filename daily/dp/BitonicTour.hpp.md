---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_chain_and_anchored_plans.cpp
    title: tests/daily_chain_and_anchored_plans.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/BitonicTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/BitonicTour.hpp
  bundledCode: "#line 2 \"daily/dp/BitonicTour.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/BitonicTour.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct BitonicTourResult {\n    std::uint64_t cost;\n    std::vector<std::size_t>\
    \ cycle; // starts at 0; return to 0 is implicit\n};\n\ntemplate<class Distance>\n\
    BitonicTourResult bitonic_tour(std::size_t n,Distance distance) {\n    using U=std::uint64_t;\n\
    \    if(!n)return {0,{}};\n    if(n==1)return {0,{0}};\n    const auto add=[](std::optional<U>\
    \ x,U y)->std::optional<U>{\n        if(!x || y>std::numeric_limits<U>::max()-*x)return\
    \ std::nullopt;\n        return *x+y;\n    };\n    const U first=distance(0,1);\n\
    \    if(n==2){\n        auto c=add(first,first);\n        if(!c)throw std::overflow_error(\"\
    bitonic tour cost\");\n        return {*c,{0,1}};\n    }\n    std::vector<std::optional<U>>\
    \ dp(n);\n    std::vector<std::size_t> pred(n);\n    dp[0]=first;\n    for(std::size_t\
    \ r=2;r<n;++r){\n        std::optional<U> best;\n        const U consecutive=distance(r-1,r);\n\
    \        for(std::size_t l=0;l+1<r;++l){\n            const auto c=add(dp[l],distance(l,r));\n\
    \            if(c && (!best || *c<*best)){best=c;pred[r]=l;}\n            dp[l]=add(dp[l],consecutive);\n\
    \        }\n        dp[r-1]=best;\n    }\n    const auto cost=add(dp[n-2],distance(n-2,n-1));\n\
    \    if(!cost)throw std::overflow_error(\"bitonic tour cost\");\n\n    std::vector<std::array<std::size_t,2>>\
    \ adj(n);\n    std::vector<unsigned> degree(n);\n    const auto connect=[&](std::size_t\
    \ i,std::size_t j){adj[i][degree[i]++]=j;adj[j][degree[j]++]=i;};\n    connect(n-2,n-1);\n\
    \    for(auto l=n-2,r=n-1;r>1;--r){\n        if(l<r-1)connect(r-1,r);\n      \
    \  else{l=pred[r];connect(l,r);}\n    }\n    connect(0,1);\n    BitonicTourResult\
    \ ans{*cost,{}};\n    for(std::size_t v=0,p=n;ans.cycle.size()<n;){\n        ans.cycle.push_back(v);\n\
    \        const auto after=adj[v][0]==p?adj[v][1]:adj[v][0];\n        p=v;v=after;\n\
    \    }\n    return ans;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/BitonicTour.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/BitonicTour.hpp.html\n#include\
    \ <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct BitonicTourResult {\n    std::uint64_t cost;\n    std::vector<std::size_t>\
    \ cycle; // starts at 0; return to 0 is implicit\n};\n\ntemplate<class Distance>\n\
    BitonicTourResult bitonic_tour(std::size_t n,Distance distance) {\n    using U=std::uint64_t;\n\
    \    if(!n)return {0,{}};\n    if(n==1)return {0,{0}};\n    const auto add=[](std::optional<U>\
    \ x,U y)->std::optional<U>{\n        if(!x || y>std::numeric_limits<U>::max()-*x)return\
    \ std::nullopt;\n        return *x+y;\n    };\n    const U first=distance(0,1);\n\
    \    if(n==2){\n        auto c=add(first,first);\n        if(!c)throw std::overflow_error(\"\
    bitonic tour cost\");\n        return {*c,{0,1}};\n    }\n    std::vector<std::optional<U>>\
    \ dp(n);\n    std::vector<std::size_t> pred(n);\n    dp[0]=first;\n    for(std::size_t\
    \ r=2;r<n;++r){\n        std::optional<U> best;\n        const U consecutive=distance(r-1,r);\n\
    \        for(std::size_t l=0;l+1<r;++l){\n            const auto c=add(dp[l],distance(l,r));\n\
    \            if(c && (!best || *c<*best)){best=c;pred[r]=l;}\n            dp[l]=add(dp[l],consecutive);\n\
    \        }\n        dp[r-1]=best;\n    }\n    const auto cost=add(dp[n-2],distance(n-2,n-1));\n\
    \    if(!cost)throw std::overflow_error(\"bitonic tour cost\");\n\n    std::vector<std::array<std::size_t,2>>\
    \ adj(n);\n    std::vector<unsigned> degree(n);\n    const auto connect=[&](std::size_t\
    \ i,std::size_t j){adj[i][degree[i]++]=j;adj[j][degree[j]++]=i;};\n    connect(n-2,n-1);\n\
    \    for(auto l=n-2,r=n-1;r>1;--r){\n        if(l<r-1)connect(r-1,r);\n      \
    \  else{l=pred[r];connect(l,r);}\n    }\n    connect(0,1);\n    BitonicTourResult\
    \ ans{*cost,{}};\n    for(std::size_t v=0,p=n;ans.cycle.size()<n;){\n        ans.cycle.push_back(v);\n\
    \        const auto after=adj[v][0]==p?adj[v][1]:adj[v][0];\n        p=v;v=after;\n\
    \    }\n    return ans;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/BitonicTour.hpp
  requiredBy:
  - tests/daily_chain_and_anchored_plans.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/BitonicTour.hpp
layout: document
title: "2\u672C\u306E\u6607\u9806\u7D4C\u8DEF\u304B\u3089\u306A\u308B\u6700\u77ED\u30D3\
  \u30C8\u30CB\u30C3\u30AF\u5DE1\u56DE"
---

順序付き頂点列と辺の費用に対して、先頭から末尾までの2本の昇順経路を合わせて全頂点を巡回する最小費用と巡回順を求める。平面点を座標順に並べたビトニック巡回などに使える。

## API

- `bitonic_tour(n,distance)`： `distance(i,j)` は0始まりの $i<j$ に対する無向辺の費用。同じ辺も再照会する場合があるため、同じ引数には同じ値を返す。
- `cost` が最小値、`cycle` は頂点0から始まる巡回順。末尾から0へ戻るので、閉路を閉じるための0は重複して含まない。
- 空列は費用0の空巡回、1点は費用0で巡回順 `[0]`。いずれも費用コールバックは呼ばない。2点は同じ辺を往復する。

## 制約（適用条件）

- 辺費用・結果は符号なし64ビット。最小費用が範囲外なら `std::overflow_error`。範囲外の途中候補は除外して、有効な最小値が残るなら返す。
- 2本の経路の末端を状態にしたDPを1列ずつ更新する。頂点数 $N$ で時間 $O(N^2)$、空間 $O(N)$（費用の呼び出しが定数時間の場合）。

検索例：左右単調なTSP巡回、x順を守る二経路、bitonic traveling salesman tour.
