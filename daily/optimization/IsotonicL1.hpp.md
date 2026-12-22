---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_geometric_and_sequence_optimization.cpp
    title: tests/daily_geometric_and_sequence_optimization.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/IsotonicL1.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/IsotonicL1.hpp
  bundledCode: "#line 2 \"daily/optimization/IsotonicL1.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/IsotonicL1.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\n\nstruct IsotonicL1Result {\n    std::uint64_t cost;\n\
    \    std::vector<std::int64_t> values;\n};\n\ninline IsotonicL1Result isotonic_l1(std::span<const\
    \ std::int64_t> a) {\n    using U = std::uint64_t;\n    IsotonicL1Result result{0,{}};\n\
    \    std::priority_queue<std::int64_t> left;\n    result.values.reserve(a.size());\n\
    \    for (auto x:a) {\n        left.push(x);\n        if (left.top()>x) {left.pop();left.push(x);}\n\
    \        result.values.push_back(left.top());\n    }\n    for (auto i=a.size();i>1;--i)\n\
    \        result.values[i-2]=std::min(result.values[i-2],result.values[i-1]);\n\
    \    for (std::size_t i=0;i<a.size();++i) {\n        const auto y=result.values[i];\n\
    \        const U d=a[i]<y?U(y)-U(a[i]):U(a[i])-U(y);\n        if (d>std::numeric_limits<U>::max()-result.cost)\n\
    \            throw std::overflow_error(\"isotonic L1 distance\");\n        result.cost+=d;\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/IsotonicL1.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/IsotonicL1.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\n\nstruct IsotonicL1Result {\n    std::uint64_t cost;\n\
    \    std::vector<std::int64_t> values;\n};\n\ninline IsotonicL1Result isotonic_l1(std::span<const\
    \ std::int64_t> a) {\n    using U = std::uint64_t;\n    IsotonicL1Result result{0,{}};\n\
    \    std::priority_queue<std::int64_t> left;\n    result.values.reserve(a.size());\n\
    \    for (auto x:a) {\n        left.push(x);\n        if (left.top()>x) {left.pop();left.push(x);}\n\
    \        result.values.push_back(left.top());\n    }\n    for (auto i=a.size();i>1;--i)\n\
    \        result.values[i-2]=std::min(result.values[i-2],result.values[i-1]);\n\
    \    for (std::size_t i=0;i<a.size();++i) {\n        const auto y=result.values[i];\n\
    \        const U d=a[i]<y?U(y)-U(a[i]):U(a[i])-U(y);\n        if (d>std::numeric_limits<U>::max()-result.cost)\n\
    \            throw std::overflow_error(\"isotonic L1 distance\");\n        result.cost+=d;\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/IsotonicL1.hpp
  requiredBy:
  - tests/daily_geometric_and_sequence_optimization.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/IsotonicL1.hpp
layout: document
title: "\u7D76\u5BFE\u8AA4\u5DEE\u3092\u6700\u5C0F\u306B\u3059\u308B\u5358\u8ABF\u56DE\
  \u5E30"
---

整数列 $a$ に対し、広義増加列 $b$ のうち $$\sum_i \lvert a_i-b_i\rvert$$ が最小のものを求める。

## API

- `eez::daily::isotonic_l1(a)`：`std::span<const std::int64_t>` を受け取り、最小誤差 `cost` と、同じ長さの最適な整数列の一つ `values` を返す。空列では空の列と費用0。

## 使用例

列を並べ替えるのではなく、値を変更して非減少にする。この入力では最小誤差は2。

~~~cpp
#include "daily/optimization/IsotonicL1.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>

int main() {
    using namespace eez::daily;
    const std::int64_t a[]{3,1,2};
    const auto r = isotonic_l1(a);
    assert(r.cost == 2 && std::is_sorted(r.values.begin(), r.values.end()));
}
~~~

## 制約（適用条件）

- 入力値と出力値は符号付き64ビット。符号付き範囲全体の値を使えるが、最小誤差が `std::uint64_t` に収まらないと `std::overflow_error`。非減少・重みなしの問題を扱い、同じ最小値を達成する他の列は列挙しない。
- 最大ヒープから接頭辞の最適な末尾を求め、後ろから次の値以下になるよう復元する。
- 列長 $N\ge2$ で時間 $O(N\log N)$、追加領域 $O(N)$。$N\le1$ は定数時間。
