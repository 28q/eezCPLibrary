---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_longest_common_monotone_subsequence.cpp
    title: tests/daily_longest_common_monotone_subsequence.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LongestCommonMonotoneSubsequence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestCommonMonotoneSubsequence.hpp
  bundledCode: "#line 2 \"daily/algorithm/LongestCommonMonotoneSubsequence.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LongestCommonMonotoneSubsequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class CommonMonotoneOrder { strict,weak };\n\n\
    namespace common_monotone_detail {\ntemplate<class A,class B,class Less,class\
    \ State,class Combine,class Match>\nState solve(const A& a,const B& b,CommonMonotoneOrder\
    \ order,const Less& less,\n            State initial,Combine combine,Match match)\
    \ {\n    const auto n = std::size_t(a.size()), m = std::size_t(b.size());\n  \
    \  if (!n || !m) return initial;\n    std::vector<State> dp(m,initial);\n    for\
    \ (std::size_t i = 0; i < n; ++i) {\n        State best = initial;\n        for\
    \ (std::size_t j = 0; j < m; ++j) {\n            if (less(b[j],a[i])) best = combine(best,dp[j]);\n\
    \            else if (!less(a[i],b[j])) {\n                auto previous = dp[j];\n\
    \                dp[j] = match(previous,best,i,j);\n                // Weak mode\
    \ may use b[j] for future columns, but only from the old row.\n              \
    \  if (order == CommonMonotoneOrder::weak) best = combine(best,previous);\n  \
    \          }\n        }\n    }\n    for (const auto& x : dp) initial = combine(initial,x);\n\
    \    return initial;\n}\n}  // namespace common_monotone_detail\n\ntemplate<class\
    \ A,class B,class Less = std::less<>>\nstd::size_t lcms_length(const A& a,const\
    \ B& b,CommonMonotoneOrder order = CommonMonotoneOrder::strict,\n            \
    \            Less less = {}) {\n    return common_monotone_detail::solve(a,b,order,less,std::size_t{0},\n\
    \        [](auto x,auto y) { return std::max(x,y); },\n        [](auto x,auto\
    \ y,auto,auto) { return std::max(x,y+1); });\n}\n\ntemplate<class A,class B,class\
    \ Less = std::less<>>\nstd::vector<std::pair<std::size_t,std::size_t>> lcms_witness(\n\
    \    const A& a,const B& b,CommonMonotoneOrder order = CommonMonotoneOrder::strict,Less\
    \ less = {}) {\n    struct Trace { std::size_t a,b,prev; };\n    struct State\
    \ { std::size_t length = 0,end = 0; };\n    std::vector<Trace> nodes(1);\n   \
    \ const auto last = common_monotone_detail::solve(a,b,order,less,State{},\n  \
    \      [](State x,State y) { return y.length > x.length ? y : x; },\n        [&](State\
    \ old,State best,std::size_t i,std::size_t j) {\n            if (best.length <\
    \ old.length) return old;\n            const auto id = nodes.size();\n       \
    \     nodes.push_back({i,j,best.end});\n            return State{best.length+1,id};\n\
    \        });\n    std::vector<std::pair<std::size_t,std::size_t>> out;\n    out.reserve(last.length);\n\
    \    for (auto i = last.end; i; i = nodes[i].prev) out.emplace_back(nodes[i].a,nodes[i].b);\n\
    \    std::reverse(out.begin(),out.end());\n    return out;\n}\n\n// The count\
    \ is of pairs of index embeddings, not distinct value sequences.\ntemplate<class\
    \ A,class B,class Count,class Add,class Less = std::less<>>\nstd::pair<std::size_t,Count>\
    \ lcms_count_with(\n    const A& a,const B& b,Count one,Add add,CommonMonotoneOrder\
    \ order = CommonMonotoneOrder::strict,\n    Less less = {}) {\n    using State\
    \ = std::pair<std::size_t,Count>;\n    const auto combine = [&](const State& x,const\
    \ State& y) -> State {\n        if (x.first > y.first || y.first == 0) return\
    \ x;\n        if (y.first > x.first) return y;\n        return {x.first,add(x.second,y.second)};\n\
    \    };\n    return common_monotone_detail::solve(a,b,order,less,State{0,std::move(one)},combine,\n\
    \        [&](const State& old,const State& best,auto,auto) {\n            return\
    \ combine(old,State{best.first+1,best.second});\n        });\n}\n\ntemplate<class\
    \ A,class B,class Less = std::less<>>\nstd::pair<std::size_t,std::optional<std::uint64_t>>\
    \ lcms_count(\n    const A& a,const B& b,CommonMonotoneOrder order = CommonMonotoneOrder::strict,Less\
    \ less = {}) {\n    using C = std::optional<std::uint64_t>;\n    return lcms_count_with(a,b,C{1},[](C\
    \ x,C y) -> C {\n        if (!x || !y || *y > std::numeric_limits<std::uint64_t>::max()-*x)\
    \ return std::nullopt;\n        return *x+*y;\n    },order,std::move(less));\n\
    }\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestCommonMonotoneSubsequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LongestCommonMonotoneSubsequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class CommonMonotoneOrder { strict,weak };\n\n\
    namespace common_monotone_detail {\ntemplate<class A,class B,class Less,class\
    \ State,class Combine,class Match>\nState solve(const A& a,const B& b,CommonMonotoneOrder\
    \ order,const Less& less,\n            State initial,Combine combine,Match match)\
    \ {\n    const auto n = std::size_t(a.size()), m = std::size_t(b.size());\n  \
    \  if (!n || !m) return initial;\n    std::vector<State> dp(m,initial);\n    for\
    \ (std::size_t i = 0; i < n; ++i) {\n        State best = initial;\n        for\
    \ (std::size_t j = 0; j < m; ++j) {\n            if (less(b[j],a[i])) best = combine(best,dp[j]);\n\
    \            else if (!less(a[i],b[j])) {\n                auto previous = dp[j];\n\
    \                dp[j] = match(previous,best,i,j);\n                // Weak mode\
    \ may use b[j] for future columns, but only from the old row.\n              \
    \  if (order == CommonMonotoneOrder::weak) best = combine(best,previous);\n  \
    \          }\n        }\n    }\n    for (const auto& x : dp) initial = combine(initial,x);\n\
    \    return initial;\n}\n}  // namespace common_monotone_detail\n\ntemplate<class\
    \ A,class B,class Less = std::less<>>\nstd::size_t lcms_length(const A& a,const\
    \ B& b,CommonMonotoneOrder order = CommonMonotoneOrder::strict,\n            \
    \            Less less = {}) {\n    return common_monotone_detail::solve(a,b,order,less,std::size_t{0},\n\
    \        [](auto x,auto y) { return std::max(x,y); },\n        [](auto x,auto\
    \ y,auto,auto) { return std::max(x,y+1); });\n}\n\ntemplate<class A,class B,class\
    \ Less = std::less<>>\nstd::vector<std::pair<std::size_t,std::size_t>> lcms_witness(\n\
    \    const A& a,const B& b,CommonMonotoneOrder order = CommonMonotoneOrder::strict,Less\
    \ less = {}) {\n    struct Trace { std::size_t a,b,prev; };\n    struct State\
    \ { std::size_t length = 0,end = 0; };\n    std::vector<Trace> nodes(1);\n   \
    \ const auto last = common_monotone_detail::solve(a,b,order,less,State{},\n  \
    \      [](State x,State y) { return y.length > x.length ? y : x; },\n        [&](State\
    \ old,State best,std::size_t i,std::size_t j) {\n            if (best.length <\
    \ old.length) return old;\n            const auto id = nodes.size();\n       \
    \     nodes.push_back({i,j,best.end});\n            return State{best.length+1,id};\n\
    \        });\n    std::vector<std::pair<std::size_t,std::size_t>> out;\n    out.reserve(last.length);\n\
    \    for (auto i = last.end; i; i = nodes[i].prev) out.emplace_back(nodes[i].a,nodes[i].b);\n\
    \    std::reverse(out.begin(),out.end());\n    return out;\n}\n\n// The count\
    \ is of pairs of index embeddings, not distinct value sequences.\ntemplate<class\
    \ A,class B,class Count,class Add,class Less = std::less<>>\nstd::pair<std::size_t,Count>\
    \ lcms_count_with(\n    const A& a,const B& b,Count one,Add add,CommonMonotoneOrder\
    \ order = CommonMonotoneOrder::strict,\n    Less less = {}) {\n    using State\
    \ = std::pair<std::size_t,Count>;\n    const auto combine = [&](const State& x,const\
    \ State& y) -> State {\n        if (x.first > y.first || y.first == 0) return\
    \ x;\n        if (y.first > x.first) return y;\n        return {x.first,add(x.second,y.second)};\n\
    \    };\n    return common_monotone_detail::solve(a,b,order,less,State{0,std::move(one)},combine,\n\
    \        [&](const State& old,const State& best,auto,auto) {\n            return\
    \ combine(old,State{best.first+1,best.second});\n        });\n}\n\ntemplate<class\
    \ A,class B,class Less = std::less<>>\nstd::pair<std::size_t,std::optional<std::uint64_t>>\
    \ lcms_count(\n    const A& a,const B& b,CommonMonotoneOrder order = CommonMonotoneOrder::strict,Less\
    \ less = {}) {\n    using C = std::optional<std::uint64_t>;\n    return lcms_count_with(a,b,C{1},[](C\
    \ x,C y) -> C {\n        if (!x || !y || *y > std::numeric_limits<std::uint64_t>::max()-*x)\
    \ return std::nullopt;\n        return *x+*y;\n    },order,std::move(less));\n\
    }\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LongestCommonMonotoneSubsequence.hpp
  requiredBy:
  - tests/daily_longest_common_monotone_subsequence.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LongestCommonMonotoneSubsequence.hpp
layout: document
title: "\u6700\u9577\u5171\u901A\u5358\u8ABF\u90E8\u5206\u5217"
---

二つの列 $A,B$ が与えられる。
両方に部分列として現れ、値が単調に並ぶ最長の列を求める。

最長長だけでなく、実際に採用する位置の組や、最長となる位置の選び方の個数も求められる。

## API

- `lcms_length(a,b,order,less)`：最長長。
- `lcms_witness(a,b,order,less)`：最長となる一例を、 $A,B$ それぞれの $0$ 始まり添字の組の列として返す。
- `lcms_count(a,b,order,less)`： `{length,count}`。最長となる添字列の**対**の個数を返す。同じ値列でも位置が異なれば別に数える。返り値は `std::pair<size_t,std::optional<uint64_t>>`。個数が `uint64_t` に収まらなければ第 2 要素だけ `nullopt` になり、最長長は返る。
- `lcms_count_with(a,b,one,add,order,less)`：同じ個数を指定の演算で数える。 `one` は一通りを表す値。 `add(x,y)` で二つの個数を足す。加算は結合的・可換にする。剰余を取りながら数える場合に使える。

`CommonMonotoneOrder::strict`（既定）は狭義単調、 `weak` は等しい値の連続も認める。
比較の既定値は `std::less<>`。 `std::greater<>` に替えると減少方向になり、比較上の同値は照合で同じ値として扱う。
一致する値がない場合など、空部分列だけが最適なら長さ $0$、通常の個数 $1$（指定演算版は `one`）、復元結果は空。比較器は両方の列の値に共通の狭義弱順序を与えること。

## 計算量

両列が非空なら、列長 $N,M$ に対しすべての API が時間 $O(NM)$。どちらかが空なら定数時間。
長さ・個数の追加領域は $O(M)$。短い方の列を第 2 引数にすると作業領域を抑えられる。引数を入れ替えて復元した場合は、各添字対も入れ替えて読む。
復元の領域は $O(M+R)$、 $R$ は各終着位置で最長長が増えた回数の合計（高々一致する添字対の個数）。

$A$ を一つ読み進め、 $B$ の各位置を末尾とする最長長を更新する。
同値を許す場合は、直前の列までの状態だけを続く候補に使う。同じ $A$ の位置を一つの部分列で二度使わないため。

[Codeforces 10D: LCIS](https://codeforces.com/problemset/problem/10/D) は、狭義増加の最長共通部分列を実際に復元する場合に対応する。
