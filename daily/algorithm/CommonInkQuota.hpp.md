---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_19.cpp
    title: tests/multiset_expansion_19.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_19_samples.cpp
    title: tests/multiset_expansion_19_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CommonInkQuota.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonInkQuota.hpp
  bundledCode: "#line 2 \"daily/algorithm/CommonInkQuota.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CommonInkQuota.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::uint32_t>>\ncommon_ink_quota(std::span<const\
    \ std::vector<std::uint32_t>> caps, std::uint64_t total) {\n    if (caps.empty())\n\
    \        throw std::invalid_argument(\"need a printer\");\n    auto color = caps[0];\n\
    \    for (auto const &v : caps) {\n        if (v.size() != color.size())\n   \
    \         throw std::invalid_argument(\"same color count\");\n        for (std::size_t\
    \ j = 0; j < v.size(); ++j)\n            color[j] = std::min(color[j], v[j]);\n\
    \    }\n    for (auto &x : color) {\n        x = static_cast<std::uint32_t>(std::min<std::uint64_t>(x,\
    \ total));\n        total -= x;\n    }\n    if (total)\n        return std::nullopt;\n\
    \    return color;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonInkQuota.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CommonInkQuota.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::uint32_t>>\ncommon_ink_quota(std::span<const\
    \ std::vector<std::uint32_t>> caps, std::uint64_t total) {\n    if (caps.empty())\n\
    \        throw std::invalid_argument(\"need a printer\");\n    auto color = caps[0];\n\
    \    for (auto const &v : caps) {\n        if (v.size() != color.size())\n   \
    \         throw std::invalid_argument(\"same color count\");\n        for (std::size_t\
    \ j = 0; j < v.size(); ++j)\n            color[j] = std::min(color[j], v[j]);\n\
    \    }\n    for (auto &x : color) {\n        x = static_cast<std::uint32_t>(std::min<std::uint64_t>(x,\
    \ total));\n        total -= x;\n    }\n    if (total)\n        return std::nullopt;\n\
    \    return color;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CommonInkQuota.hpp
  requiredBy:
  - tests/multiset_expansion_19_samples.cpp
  - tests/multiset_expansion_19.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CommonInkQuota.hpp
layout: document
title: "\u3069\u306E\u5370\u5237\u6A5F\u3067\u3082\u5358\u72EC\u3067\u8CC4\u3048\u308B\
  \u5171\u901A\u306E\u8272\u914D\u5408\u3092\u6307\u5B9A\u7DCF\u91CF\u3060\u3051\u4F5C\
  \u308B"
---

各印刷機に色別容量がある。どの印刷機一台だけに任せても同じ配合を出力でき、全色の使用量合計はちょうど $T$ とする。 条件を満たす色ごとの整数使用量を一例返し、無理なら解なし。

## API

`common_ink_quota(capacities,total)`。機械一台以上、全行同じ色数。各セル非負32ビット、必要総量非負64ビット。0色では目標0だけ可能。

~~~cpp
#include "daily/algorithm/CommonInkQuota.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint32_t>>a{ {2,7},{4,3} }; auto z=common_ink_quota(a,5); assert(z && (*z)[0]==2 && (*z)[1]==3 && !common_ink_quota(a,6));
}
~~~

## 正当性と計算量

全機で使える各色の上限はその列の最小値。それらの直積の中で所要量を満たせばよい。順に必要残量と列上限の小さい方だけ使うと、総容量が足りる場合だけ残量が0になる。

機械数 $M$、色数 $C$ に対し時間 $O(M(C+1))$、空間 $O(C)$。
