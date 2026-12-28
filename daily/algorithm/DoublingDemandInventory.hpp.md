---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_41.cpp
    title: tests/multiset_expansion_41.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_41_samples.cpp
    title: tests/multiset_expansion_41_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DoublingDemandInventory.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoublingDemandInventory.hpp
  bundledCode: "#line 2 \"daily/algorithm/DoublingDemandInventory.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DoublingDemandInventory.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nstruct DoublingDemandResult\
    \ {\n  std::optional<std::size_t> first_shortage;\n  std::uint32_t final_residue;\n\
    };\ninline DoublingDemandResult doubling_demand_inventory(std::span<const std::uint64_t>\
    \ use,\n                                                      std::uint64_t initial,\
    \ std::uint32_t mod) {\n  if (!mod) {\n    throw std::invalid_argument(\"positive\
    \ modulus required\");\n  }\n  std::uint64_t h = 0;\n  for (auto d : use) {\n\
    \    h = std::max(h, d);\n  }\n  auto x = std::min(h, initial);\n  std::uint64_t\
    \ r = initial % mod;\n  for (std::size_t i = 0; i < use.size(); ++i) {\n    auto\
    \ d = use[i];\n    if (x < d / 2 + (d & 1)) {\n      return {i, 0};\n    }\n \
    \   if (x >= d) {\n      x += std::min(h - x, x - d);\n    } else {\n      x -=\
    \ d - x;\n    }\n    r = (2 * r + mod - d % mod) % mod;\n  }\n  return {std::nullopt,\
    \ static_cast<std::uint32_t>(r)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoublingDemandInventory.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DoublingDemandInventory.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nstruct DoublingDemandResult\
    \ {\n  std::optional<std::size_t> first_shortage;\n  std::uint32_t final_residue;\n\
    };\ninline DoublingDemandResult doubling_demand_inventory(std::span<const std::uint64_t>\
    \ use,\n                                                      std::uint64_t initial,\
    \ std::uint32_t mod) {\n  if (!mod) {\n    throw std::invalid_argument(\"positive\
    \ modulus required\");\n  }\n  std::uint64_t h = 0;\n  for (auto d : use) {\n\
    \    h = std::max(h, d);\n  }\n  auto x = std::min(h, initial);\n  std::uint64_t\
    \ r = initial % mod;\n  for (std::size_t i = 0; i < use.size(); ++i) {\n    auto\
    \ d = use[i];\n    if (x < d / 2 + (d & 1)) {\n      return {i, 0};\n    }\n \
    \   if (x >= d) {\n      x += std::min(h - x, x - d);\n    } else {\n      x -=\
    \ d - x;\n    }\n    r = (2 * r + mod - d % mod) % mod;\n  }\n  return {std::nullopt,\
    \ static_cast<std::uint32_t>(r)};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DoublingDemandInventory.hpp
  requiredBy:
  - tests/multiset_expansion_41_samples.cpp
  - tests/multiset_expansion_41.cpp
  timestamp: '2026-12-28 17:46:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DoublingDemandInventory.hpp
layout: document
title: "\u5404\u671F\u306B\u500D\u5897\u3059\u308B\u5728\u5EAB\u3067\u6307\u5B9A\u6D88\
  \u8CBB\u3092\u6E80\u305F\u305B\u308B\u304B\u3092\u5224\u5B9A\u3059\u308B"
---

各期のはじめに在庫が2倍になり、次に指定数を消費する。非負の消費列と初期量、正の法を与える。 不足した最初の期を返す。最後まで足りれば、巨大な在庫を多倍長整数に展開せず指定法での残数を返す。

## API

<code>doubling_demand_inventory(use,initial,mod)</code>。需要と初期在庫は64ビット符号なし、法は正の32ビット。成功時は <code>first_shortage</code> が nullopt。

~~~cpp
#include "daily/algorithm/DoublingDemandInventory.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> u{0,3,3};auto r=doubling_demand_inventory(u,1,7);assert(r.first_shortage==2);
}
~~~

## 正当性と計算量

全期間最大需要を $H$ とする。在庫が $H$ 以上なら次期の消費後も $H$ 以上なので不足判定用には $H$ に切り詰められる。倍増判定は半分との比較で行い、剰余は別に更新する。

時間 $O(N)$、補助空間 $O(1)$。
