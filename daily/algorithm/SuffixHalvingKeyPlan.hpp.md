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
title: "\u73FE\u5728\u5024\u304B\u3089\u5B9A\u6570\u6E1B\u7B97\u3057\u3066\u53D6\u5F97\
  \u3059\u308B\u304B\u63A5\u5C3E\u8F9E\u3092\u534A\u6E1B\u3057\u3066\u53D6\u5F97\u3059\
  \u308B\u7DCF\u548C\u6700\u5927\u5316"
---

整数列を先頭から順に処理する。各段階で先頭値から固定費用を引いた値を得るか、残りの全値を切り捨て半減してから先頭値を得る。得られる総和を最大化する。 最大純利益と各箱の鍵の選択。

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
