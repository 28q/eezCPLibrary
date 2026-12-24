---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_10.cpp
    title: tests/sequence_transforms/range_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EveryWindowThresholdRaises.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EveryWindowThresholdRaises.hpp
  bundledCode: "#line 2 \"daily/algorithm/EveryWindowThresholdRaises.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EveryWindowThresholdRaises.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <utility>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct ThresholdWindowRaises\
    \ {\n    std::uint64_t units;\n    std::vector<std::size_t> raised;\n};\n// Raise\
    \ points by unit increments until EVERY width-w window has a point >= threshold.\n\
    inline std::optional<ThresholdWindowRaises>\nevery_window_threshold_raises(std::span<const\
    \ int> p, std::size_t w, int threshold) {\n    if (!w)\n        return std::nullopt;\n\
    \    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"window length\");\n    if (w > p.size())\n        return\
    \ ThresholdWindowRaises{0, {}};\n    const int n = int(p.size()), k = int(w);\n\
    \    std::deque<std::pair<int, std::uint64_t>> dq{{-1, 0}};\n    std::vector<int>\
    \ previous(n);\n    ThresholdWindowRaises out{0, {}};\n    for (int i = 0;; ++i)\
    \ {\n        while (dq.front().first < i - k)\n            dq.pop_front();\n \
    \       const auto [prev, best] = dq.front();\n        if (i == n) {\n       \
    \     out.units = best;\n            for (int x = prev; x >= 0; x = previous[x])\n\
    \                if (p[x] < threshold)\n                    out.raised.push_back(std::size_t(x));\n\
    \            break;\n        }\n        const auto val =\n            best + std::uint64_t(std::max<std::int64_t>(0,\
    \ std::int64_t(threshold) - p[i]));\n        previous[i] = prev;\n        while\
    \ (!dq.empty() && dq.back().second >= val)\n            dq.pop_back();\n     \
    \   dq.emplace_back(i, val);\n    }\n    std::reverse(out.raised.begin(), out.raised.end());\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EveryWindowThresholdRaises.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EveryWindowThresholdRaises.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <utility>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct ThresholdWindowRaises\
    \ {\n    std::uint64_t units;\n    std::vector<std::size_t> raised;\n};\n// Raise\
    \ points by unit increments until EVERY width-w window has a point >= threshold.\n\
    inline std::optional<ThresholdWindowRaises>\nevery_window_threshold_raises(std::span<const\
    \ int> p, std::size_t w, int threshold) {\n    if (!w)\n        return std::nullopt;\n\
    \    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"window length\");\n    if (w > p.size())\n        return\
    \ ThresholdWindowRaises{0, {}};\n    const int n = int(p.size()), k = int(w);\n\
    \    std::deque<std::pair<int, std::uint64_t>> dq{{-1, 0}};\n    std::vector<int>\
    \ previous(n);\n    ThresholdWindowRaises out{0, {}};\n    for (int i = 0;; ++i)\
    \ {\n        while (dq.front().first < i - k)\n            dq.pop_front();\n \
    \       const auto [prev, best] = dq.front();\n        if (i == n) {\n       \
    \     out.units = best;\n            for (int x = prev; x >= 0; x = previous[x])\n\
    \                if (p[x] < threshold)\n                    out.raised.push_back(std::size_t(x));\n\
    \            break;\n        }\n        const auto val =\n            best + std::uint64_t(std::max<std::int64_t>(0,\
    \ std::int64_t(threshold) - p[i]));\n        previous[i] = prev;\n        while\
    \ (!dq.empty() && dq.back().second >= val)\n            dq.pop_back();\n     \
    \   dq.emplace_back(i, val);\n    }\n    std::reverse(out.raised.begin(), out.raised.end());\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EveryWindowThresholdRaises.hpp
  requiredBy:
  - tests/sequence_transforms/range_10.cpp
  timestamp: '2026-12-25 02:39:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EveryWindowThresholdRaises.hpp
layout: document
title: "\u5168\u3066\u306E\u9577\u3055 W \u306E\u7A93\u306B\u3057\u304D\u3044\u5024\
  \u4EE5\u4E0A\u306E\u8981\u7D20\u3092\u4F5C\u308B"
---

整数列の点に 1 ずつ加え、長さ W の各区間がしきい値 T 以上の要素を少なくとも一つ含むようにする。 最小単位手数と T まで持ち上げる添字。

## API

`eez::daily::every_window_threshold_raises(p,w,threshold)`

W>長さなら条件は空で 0 手。W=0 は std::nullopt。変更不要な点は raised に含まない。N≤INT_MAX。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/EveryWindowThresholdRaises.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,0,0};
    auto a=every_window_threshold_raises(p,3,5);
    assert(a && a->units==5 && a->raised.size()==1);
}
~~~

## 成立する理由

条件を満たす選択点を並べ、列外の仮想点 −1,N を加えると隣の差が全て W 以下であることと同値。点 i を次に選ぶ費用は $\max(0,T-P_i)$ で、遷移元は直前 W 個の点。スライド最小値の単調デックで最安値と前駆を得る。
