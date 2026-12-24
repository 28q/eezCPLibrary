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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SuffixHalvingKeyPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SuffixHalvingKeyPlan.hpp
  bundledCode: "#line 2 \"daily/algorithm/SuffixHalvingKeyPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SuffixHalvingKeyPlan.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct SuffixKeyPlan {\n    std::int64_t\
    \ gain;\n    std::vector<bool> halves;\n};\n// Process chests left to right. A\
    \ paid key collects the current amount minus price;\n// a free key first halves\
    \ this and all subsequent chests (round down), then collects.\ninline std::optional<SuffixKeyPlan>\
    \ suffix_halving_key_plan(std::span<const int> p, int price) {\n    if (price\
    \ < 0)\n        return std::nullopt;\n    for (int x : p)\n        if (x < 0)\n\
    \            return std::nullopt;\n    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"chest length\");\n    std::array<std::int64_t,\
    \ 32> next{};\n    std::vector<std::uint32_t> choice(p.size());\n    for (auto\
    \ j = p.size(); j > 0;) {\n        --j;\n        auto row = next;\n        for\
    \ (int h = 0; h <= 31; ++h) {\n            const int step = std::min(31, h + 1);\n\
    \            const auto paid = next[h] + (p[j] >> h) - price;\n            const\
    \ auto free = next[step] + (p[j] >> step);\n            if (free > paid) {\n \
    \               row[h] = free;\n                choice[j] |= (std::uint32_t(1)\
    \ << h);\n            } else\n                row[h] = paid;\n        }\n    \
    \    next = row;\n    }\n    SuffixKeyPlan out{next[0], {}};\n    int h = 0;\n\
    \    for (auto c : choice) {\n        const bool b = ((c >> h) & 1) != 0;\n  \
    \      out.halves.push_back(b);\n        if (b)\n            h = std::min(31,\
    \ h + 1);\n    }\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SuffixHalvingKeyPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SuffixHalvingKeyPlan.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct SuffixKeyPlan {\n    std::int64_t\
    \ gain;\n    std::vector<bool> halves;\n};\n// Process chests left to right. A\
    \ paid key collects the current amount minus price;\n// a free key first halves\
    \ this and all subsequent chests (round down), then collects.\ninline std::optional<SuffixKeyPlan>\
    \ suffix_halving_key_plan(std::span<const int> p, int price) {\n    if (price\
    \ < 0)\n        return std::nullopt;\n    for (int x : p)\n        if (x < 0)\n\
    \            return std::nullopt;\n    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"chest length\");\n    std::array<std::int64_t,\
    \ 32> next{};\n    std::vector<std::uint32_t> choice(p.size());\n    for (auto\
    \ j = p.size(); j > 0;) {\n        --j;\n        auto row = next;\n        for\
    \ (int h = 0; h <= 31; ++h) {\n            const int step = std::min(31, h + 1);\n\
    \            const auto paid = next[h] + (p[j] >> h) - price;\n            const\
    \ auto free = next[step] + (p[j] >> step);\n            if (free > paid) {\n \
    \               row[h] = free;\n                choice[j] |= (std::uint32_t(1)\
    \ << h);\n            } else\n                row[h] = paid;\n        }\n    \
    \    next = row;\n    }\n    SuffixKeyPlan out{next[0], {}};\n    int h = 0;\n\
    \    for (auto c : choice) {\n        const bool b = ((c >> h) & 1) != 0;\n  \
    \      out.halves.push_back(b);\n        if (b)\n            h = std::min(31,\
    \ h + 1);\n    }\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SuffixHalvingKeyPlan.hpp
  requiredBy:
  - tests/sequence_transforms/range_09.cpp
  timestamp: '2026-12-25 02:39:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SuffixHalvingKeyPlan.hpp
layout: document
title: "\u5B9D\u7BB1\u3092\u958B\u3051\u308B\u305F\u3073\u306B\u6599\u91D1\u3092\u6255\
  \u3046\u304B\u6B8B\u308A\u5168\u4F53\u3092\u534A\u6E1B\u3059\u308B"
---

順番に箱を開け、今の額から固定料金を引いて得るか、未開封の全額を切捨て半減してから無料で得るかを選ぶ。 最大純利益と各箱の鍵の選択。

## API

`eez::daily::suffix_halving_key_plan(p,price)`

halves[i]=true は今回も半減する無料鍵。P と料金は非負、違反は std::nullopt。N≤INT_MAX。

**計算量：** $O(WN)$ 時間、$O(N+W)$ 空間。入力語長 $W=32$。

## 使用例

~~~cpp
#include "daily/algorithm/SuffixHalvingKeyPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{8,4};
    auto a=suffix_halving_key_plan(p,3);
    assert(a && a->gain==7 && !a->halves[0] && a->halves[1]);
}
~~~

## 成立する理由

今の箱に届いた時点の残りの値は、それまでの無料鍵の回数にしか依存しない。非負 int の値は 31 回で全て 0 になるので、それ以降は同一状態とみなせる。各箱を後ろから、有料で状態維持・無料で一段移動の二択として計算し選択ビットを残す。
