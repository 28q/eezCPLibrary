---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_window_frontiers_and_co_ranks.cpp
    title: tests/daily_window_frontiers_and_co_ranks.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneWindowFrontiers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneWindowFrontiers.hpp
  bundledCode: "#line 2 \"daily/algorithm/MonotoneWindowFrontiers.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneWindowFrontiers.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct MonotoneWindowInterval\
    \ {\n    std::size_t l,r;\n    bool operator==(const MonotoneWindowInterval&)\
    \ const=default;\n};\nstruct MonotoneWindowFrontiers {\n    std::vector<std::size_t>\
    \ right;\n    std::uint64_t nonempty_count=0;\n    std::optional<MonotoneWindowInterval>\
    \ shortest,longest;\n};\n\nnamespace monotone_windows_detail {\ninline void check(std::size_t\
    \ n) {\n    if (n>std::numeric_limits<std::uint32_t>::max() || n==std::numeric_limits<std::size_t>::max())\n\
    \        throw std::length_error(\"monotone window size\");\n}\ninline void add(MonotoneWindowFrontiers&\
    \ out,std::size_t l,std::size_t first,std::size_t last) {\n    if (first>last)\
    \ return;\n    out.nonempty_count+=last-first+1;\n    // Left endpoints are processed\
    \ in ascending order, so equal-length\n    // witnesses already in the result\
    \ win ties.\n    if (!out.shortest || first-l<out.shortest->r-out.shortest->l)\
    \ out.shortest=MonotoneWindowInterval{l,first};\n    if (!out.longest || last-l>out.longest->r-out.longest->l)\
    \ out.longest=MonotoneWindowInterval{l,last};\n}\n} // namespace monotone_windows_detail\n\
    \n// Every subwindow of a valid window is valid; empty windows are valid.\n//\
    \ State starts empty. try_push_right(i) pushes iff the window stays valid;\n//\
    \ false must leave the state untouched. pop_left(i) removes an active item.\n\
    template<class State>\nMonotoneWindowFrontiers monotone_max_right(std::size_t\
    \ n,State& state) {\n    monotone_windows_detail::check(n);\n    MonotoneWindowFrontiers\
    \ out;\n    out.right.reserve(n);\n    std::size_t r=0;\n    for (std::size_t\
    \ l=0;l<n;++l) {\n        while (r<n && state.try_push_right(r)) ++r;\n      \
    \  out.right.push_back(r);\n        monotone_windows_detail::add(out,l,l+1,r);\n\
    \        if (l<r) state.pop_left(l);\n        else ++r;\n    }\n    return out;\n\
    }\n\n// Every superwindow of a valid window is valid. State starts empty and\n\
    // exposes push_right(i), pop_left(i), and accepts(l,r) on the current window.\n\
    // The frontier uses n+1 for a left endpoint with no valid right endpoint.\ntemplate<class\
    \ State>\nMonotoneWindowFrontiers monotone_min_right(std::size_t n,State& state)\
    \ {\n    monotone_windows_detail::check(n);\n    MonotoneWindowFrontiers out;\n\
    \    out.right.reserve(n);\n    std::size_t r=0;\n    for (std::size_t l=0;l<n;++l)\
    \ {\n        auto valid=state.accepts(l,r);\n        while (r<n && !valid) {\n\
    \            state.push_right(r++);\n            valid=state.accepts(l,r);\n \
    \       }\n        out.right.push_back(valid?r:n+1);\n        if (valid) monotone_windows_detail::add(out,l,r==l?l+1:r,n);\n\
    \        if (l<r) state.pop_left(l);\n        else ++r;\n    }\n    return out;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneWindowFrontiers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneWindowFrontiers.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct MonotoneWindowInterval\
    \ {\n    std::size_t l,r;\n    bool operator==(const MonotoneWindowInterval&)\
    \ const=default;\n};\nstruct MonotoneWindowFrontiers {\n    std::vector<std::size_t>\
    \ right;\n    std::uint64_t nonempty_count=0;\n    std::optional<MonotoneWindowInterval>\
    \ shortest,longest;\n};\n\nnamespace monotone_windows_detail {\ninline void check(std::size_t\
    \ n) {\n    if (n>std::numeric_limits<std::uint32_t>::max() || n==std::numeric_limits<std::size_t>::max())\n\
    \        throw std::length_error(\"monotone window size\");\n}\ninline void add(MonotoneWindowFrontiers&\
    \ out,std::size_t l,std::size_t first,std::size_t last) {\n    if (first>last)\
    \ return;\n    out.nonempty_count+=last-first+1;\n    // Left endpoints are processed\
    \ in ascending order, so equal-length\n    // witnesses already in the result\
    \ win ties.\n    if (!out.shortest || first-l<out.shortest->r-out.shortest->l)\
    \ out.shortest=MonotoneWindowInterval{l,first};\n    if (!out.longest || last-l>out.longest->r-out.longest->l)\
    \ out.longest=MonotoneWindowInterval{l,last};\n}\n} // namespace monotone_windows_detail\n\
    \n// Every subwindow of a valid window is valid; empty windows are valid.\n//\
    \ State starts empty. try_push_right(i) pushes iff the window stays valid;\n//\
    \ false must leave the state untouched. pop_left(i) removes an active item.\n\
    template<class State>\nMonotoneWindowFrontiers monotone_max_right(std::size_t\
    \ n,State& state) {\n    monotone_windows_detail::check(n);\n    MonotoneWindowFrontiers\
    \ out;\n    out.right.reserve(n);\n    std::size_t r=0;\n    for (std::size_t\
    \ l=0;l<n;++l) {\n        while (r<n && state.try_push_right(r)) ++r;\n      \
    \  out.right.push_back(r);\n        monotone_windows_detail::add(out,l,l+1,r);\n\
    \        if (l<r) state.pop_left(l);\n        else ++r;\n    }\n    return out;\n\
    }\n\n// Every superwindow of a valid window is valid. State starts empty and\n\
    // exposes push_right(i), pop_left(i), and accepts(l,r) on the current window.\n\
    // The frontier uses n+1 for a left endpoint with no valid right endpoint.\ntemplate<class\
    \ State>\nMonotoneWindowFrontiers monotone_min_right(std::size_t n,State& state)\
    \ {\n    monotone_windows_detail::check(n);\n    MonotoneWindowFrontiers out;\n\
    \    out.right.reserve(n);\n    std::size_t r=0;\n    for (std::size_t l=0;l<n;++l)\
    \ {\n        auto valid=state.accepts(l,r);\n        while (r<n && !valid) {\n\
    \            state.push_right(r++);\n            valid=state.accepts(l,r);\n \
    \       }\n        out.right.push_back(valid?r:n+1);\n        if (valid) monotone_windows_detail::add(out,l,r==l?l+1:r,n);\n\
    \        if (l<r) state.pop_left(l);\n        else ++r;\n    }\n    return out;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MonotoneWindowFrontiers.hpp
  requiredBy:
  - tests/daily_window_frontiers_and_co_ranks.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonotoneWindowFrontiers.hpp
layout: document
title: "\u5C3A\u53D6\u308A\u6CD5\u306B\u3088\u308B\u53EF\u5909\u9577\u533A\u9593\u306E\
  \u5883\u754C"
---

列と、区間が条件を満たすか判定する状態が与えられる。
条件が部分区間または包含する区間に対して単調なとき、
各左端から条件を満たす右端の境界と、非空区間の総数・最短・最長を求める。

## API

- `monotone_max_right(n,state)`：条件を満たす区間の部分区間はすべて条件を満たす。どの空区間も条件を満たすと仮定する。結果 right[l] が l なら有効な非空区間はなく、N なら末尾まで有効。
  - `state.try_push_right(i)` は条件を満たす場合だけ位置 $i$ を追加して `true` を返す。失敗時は状態を変えない。
- `monotone_min_right(n,state)`：条件を満たす区間を包含する区間はすべて条件を満たす。各左端の最も左の境界を求める。
  - `state.push_right(i)` は末尾に追加し、`state.accepts(l,r)` は現在の区間 $[l,r)$ を判定する。境界がなければ $N+1$。空区間から既に条件成立なら境界は l だが、個数や長さには非空区間だけを含める。
- どちらも現在の区間に含まれるときだけ `state.pop_left(i)` で左端を外す。安定した判定を前提とし、`accepts` は区間の状態を変えないこと。開始時と正常終了時の状態は空。コールバックが例外を投げた場合は空への復元を保証しない。
- 結果の `right[l]` は左端 $0\le l<N$ ごとの排他的な右端。`monotone_min_right` の $N+1$ は該当なしで、$N$ は末尾まで伸ばすと成立する有効な境界。`nonempty_count`、`shortest`、`longest` は非空区間だけを対象とし、同じ長さなら左端が小さいものを返す。非空の解がなければ nonempty_count は0、最短と最長は nullopt。

例えば「異なる値が高々 $K$ 種類」は前者、「指定の色がすべて出現する」は後者。
例えば負数を含む列での区間和の大小は、一般には包含に対して単調ではない。
要素数は $2^{32}-1$ 以下、かつ $N+1$ が `size_t` に収まること（超過は `std::length_error`）。`nonempty_count` は `uint64_t`。

## 計算量

$N$ 要素について状態操作 $O(N)$ 回、結果の領域 $O(N)$。成功した右追加と左削除はそれぞれ高々 $N$ 回。最大右端版の追加失敗は高々 $N$ 回、最小右端版の判定は高々 $2N$ 回。$N=0$ ではコールバックなし。
対象区間の内側だけを保持する作業状態の時間・領域は別に求める。
