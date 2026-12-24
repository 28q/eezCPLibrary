---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_02.cpp
    title: tests/sequence_operations_multiset_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneTrimStickRectangles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneTrimStickRectangles.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneTrimStickRectangles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneTrimStickRectangles.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_trimmed_rectangle_area_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_trimmed_rectangle_area_detail\n\ninline std::uint64_t\
    \ maximum_trimmed_rectangle_area(std::span<const std::uint32_t> p) {\n    using\
    \ namespace maximum_trimmed_rectangle_area_detail;\n    check(p.size());\n   \
    \ std::vector<std::uint32_t> a(p.begin(), p.end());\n    std::sort(a.rbegin(),\
    \ a.rend());\n    U prev = 0, total = 0;\n    for (std::size_t i = 1; i < a.size();)\
    \ {\n        if (a[i - 1] - a[i] > 1) {\n            ++i;\n            continue;\n\
    \        }\n        U side = a[i];\n        if (!side)\n            break;\n \
    \       if (prev) {\n            U v = prev * side;\n            if (v > std::numeric_limits<U>::max()\
    \ - total)\n                throw std::overflow_error(\"rectangle area sum overflow\"\
    );\n            total += v;\n            prev = 0;\n        } else\n         \
    \   prev = side;\n        i += 2;\n    }\n    return total;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneTrimStickRectangles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneTrimStickRectangles.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_trimmed_rectangle_area_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_trimmed_rectangle_area_detail\n\ninline std::uint64_t\
    \ maximum_trimmed_rectangle_area(std::span<const std::uint32_t> p) {\n    using\
    \ namespace maximum_trimmed_rectangle_area_detail;\n    check(p.size());\n   \
    \ std::vector<std::uint32_t> a(p.begin(), p.end());\n    std::sort(a.rbegin(),\
    \ a.rend());\n    U prev = 0, total = 0;\n    for (std::size_t i = 1; i < a.size();)\
    \ {\n        if (a[i - 1] - a[i] > 1) {\n            ++i;\n            continue;\n\
    \        }\n        U side = a[i];\n        if (!side)\n            break;\n \
    \       if (prev) {\n            U v = prev * side;\n            if (v > std::numeric_limits<U>::max()\
    \ - total)\n                throw std::overflow_error(\"rectangle area sum overflow\"\
    );\n            total += v;\n            prev = 0;\n        } else\n         \
    \   prev = side;\n        i += 2;\n    }\n    return total;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OneTrimStickRectangles.hpp
  requiredBy:
  - tests/sequence_operations_multiset_02.cpp
  timestamp: '2026-12-25 01:52:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneTrimStickRectangles.hpp
layout: document
title: "\u5404\u68D2\u3092 1 \u4EE5\u5185\u3060\u3051\u524A\u3063\u3066\u9577\u65B9\
  \u5F62\u9762\u7A4D\u306E\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

各棒を高々 1 だけ短くし、等長 2 本を 2 組使って正の辺長の長方形を作る。棒は使い捨てで余りも許す。 長方形の面積和の最大値を求める。

## API

名前空間は `eez::daily`。`maximum_trimmed_rectangle_area(lengths)`。正確な答えが `uint64_t` に入らない場合は `overflow_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/OneTrimStickRectangles.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_trimmed_rectangle_area(A{8,7,6,6,3})==42);
}
~~~

## 正当性と計算量

降順の最大棒とその次の差が 2 以上なら、最大棒を使う方法はない。差が 1 以下ならその 2 本を組にできる。別々の相手と組んでいた場合も、残る旧相手はともに次棒以下かつ次棒−1以上なので、なお互いに組める。新しい 2 組の短辺を降順に並べると、元の組の辺より成分ごとに短くならない。片方しか使わなかった場合も同様。得られた辺は大きい順に 2 本ずつ組むと積の和が最大（交換不等式）。

棒数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
