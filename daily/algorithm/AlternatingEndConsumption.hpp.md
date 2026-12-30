---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_09.cpp
    title: tests/sequence_transforms/range_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingEndConsumption.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingEndConsumption.hpp
  bundledCode: "#line 2 \"daily/algorithm/AlternatingEndConsumption.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingEndConsumption.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct EndConsumptionTurn {\n    std::size_t left, right;\n    bool from_left;\n\
    \    std::int64_t amount;\n};\n// Alternate taking a shortest nonempty prefix/suffix\
    \ whose mass exceeds the last\n// turn's mass, or all remaining entries if that\
    \ threshold cannot be exceeded.\ninline std::optional<std::vector<EndConsumptionTurn>>\n\
    alternating_end_consumption(std::span<const int> p) {\n    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"candy length\");\n    for (int x : p)\n   \
    \     if (x <= 0)\n            return std::nullopt;\n    std::vector<EndConsumptionTurn>\
    \ out;\n    std::size_t l = 0, r = p.size();\n    std::int64_t last = 0;\n   \
    \ bool left = true;\n    while (l < r) {\n        const auto a = l, b = r;\n \
    \       std::int64_t sum = 0;\n        do {\n            sum += left ? p[l++]\
    \ : p[--r];\n        } while (l < r && sum <= last);\n        out.push_back({left\
    \ ? a : r, left ? l : b, left, sum});\n        last = sum;\n        left = !left;\n\
    \    }\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingEndConsumption.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingEndConsumption.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct EndConsumptionTurn {\n    std::size_t left, right;\n    bool from_left;\n\
    \    std::int64_t amount;\n};\n// Alternate taking a shortest nonempty prefix/suffix\
    \ whose mass exceeds the last\n// turn's mass, or all remaining entries if that\
    \ threshold cannot be exceeded.\ninline std::optional<std::vector<EndConsumptionTurn>>\n\
    alternating_end_consumption(std::span<const int> p) {\n    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"candy length\");\n    for (int x : p)\n   \
    \     if (x <= 0)\n            return std::nullopt;\n    std::vector<EndConsumptionTurn>\
    \ out;\n    std::size_t l = 0, r = p.size();\n    std::int64_t last = 0;\n   \
    \ bool left = true;\n    while (l < r) {\n        const auto a = l, b = r;\n \
    \       std::int64_t sum = 0;\n        do {\n            sum += left ? p[l++]\
    \ : p[--r];\n        } while (l < r && sum <= last);\n        out.push_back({left\
    \ ? a : r, left ? l : b, left, sum});\n        last = sum;\n        left = !left;\n\
    \    }\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingEndConsumption.hpp
  requiredBy:
  - tests/sequence_transforms/range_09.cpp
  timestamp: '2026-12-25 02:39:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingEndConsumption.hpp
layout: document
title: "\u76F4\u524D\u306E\u524A\u9664\u533A\u9593\u548C\u3092\u8D85\u3048\u308B\u6700\
  \u77ED\u533A\u9593\u306E\u5DE6\u53F3\u4EA4\u4E92\u524A\u9664\u5217"
---

正整数列の左右端から交互に連続区間を削除する。各回は直前の削除区間和を厳密に超える最短区間を削除し、超えられない場合は残りすべてを削除する。各回の削除区間を求める。 各手の元区間、向き、消費量。

## API

`eez::daily::alternating_end_consumption(p)`

最初は左、直前量 0。元添字の半開区間 [left,right) を返す。非正値なら std::nullopt。N≤INT_MAX。

**計算量：** $O(N)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingEndConsumption.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,2,3,4};
    auto a=alternating_end_consumption(p);
    assert(a && a->size()==3 && a->back().amount==5);
}
~~~

## 成立する理由

重みが正なので端からとって合計が初めて直前量を超えた所がただ一つの合法な停止位置。各要素に一度だけ触れる左右ポインタで全ターンを求められる。
