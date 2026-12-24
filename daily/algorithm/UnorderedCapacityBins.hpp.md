---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_05.cpp
    title: tests/sequence_operations_multiset_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UnorderedCapacityBins.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnorderedCapacityBins.hpp
  bundledCode: "#line 2 \"daily/algorithm/UnorderedCapacityBins.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UnorderedCapacityBins.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nnamespace minimum_capacity_bin_count_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace minimum_capacity_bin_count_detail\n\
    inline std::optional<std::uint64_t> minimum_capacity_bin_count(std::span<const\
    \ std::uint32_t> a,\n                                                        \
    \       std::uint64_t cap) {\n    using namespace minimum_capacity_bin_count_detail;\n\
    \n    check(a.size());\n    if (a.size() > 22)\n        throw std::length_error(\"\
    at most 22 items\");\n    if (a.empty())\n        return 0;\n    for (auto x :\
    \ a)\n        if (x > cap)\n            return std::nullopt;\n    using State\
    \ = std::pair<std::uint32_t, U>;\n    unsigned full = (1u << a.size()) - 1;\n\
    \    std::vector<State> d(full + 1, {100, 0});\n    d[0] = {1, 0};\n    for (unsigned\
    \ m = 0; m < full; ++m)\n        for (unsigned i = 0; i < a.size(); ++i)\n   \
    \         if (!(m >> i & 1)) {\n                auto [trips, last] = d[m];\n \
    \               State next =\n                    last <= cap - a[i] ? State{trips,\
    \ last + a[i]} : State{trips + 1, a[i]};\n                d[m | 1u << i] = std::min(d[m\
    \ | 1u << i], next);\n            }\n    return d[full].first;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnorderedCapacityBins.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnorderedCapacityBins.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nnamespace minimum_capacity_bin_count_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace minimum_capacity_bin_count_detail\n\
    inline std::optional<std::uint64_t> minimum_capacity_bin_count(std::span<const\
    \ std::uint32_t> a,\n                                                        \
    \       std::uint64_t cap) {\n    using namespace minimum_capacity_bin_count_detail;\n\
    \n    check(a.size());\n    if (a.size() > 22)\n        throw std::length_error(\"\
    at most 22 items\");\n    if (a.empty())\n        return 0;\n    for (auto x :\
    \ a)\n        if (x > cap)\n            return std::nullopt;\n    using State\
    \ = std::pair<std::uint32_t, U>;\n    unsigned full = (1u << a.size()) - 1;\n\
    \    std::vector<State> d(full + 1, {100, 0});\n    d[0] = {1, 0};\n    for (unsigned\
    \ m = 0; m < full; ++m)\n        for (unsigned i = 0; i < a.size(); ++i)\n   \
    \         if (!(m >> i & 1)) {\n                auto [trips, last] = d[m];\n \
    \               State next =\n                    last <= cap - a[i] ? State{trips,\
    \ last + a[i]} : State{trips + 1, a[i]};\n                d[m | 1u << i] = std::min(d[m\
    \ | 1u << i], next);\n            }\n    return d[full].first;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UnorderedCapacityBins.hpp
  requiredBy:
  - tests/sequence_operations_multiset_05.cpp
  timestamp: '2026-12-25 02:13:36+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UnorderedCapacityBins.hpp
layout: document
title: "1 \u888B\u306B\u4F55\u500B\u3067\u3082\u5165\u308B\u5BB9\u91CF\u5236\u9650\
  \u3067\u6700\u5C11\u888B\u6570\u306B\u3059\u308B"
---

分割不能な品物を容量 $C$ の袋に詰める。袋の個数以外の制約はない。 すべて入れるのに必要な最少の非空袋数を求める。

## API

名前空間は `eez::daily`。`minimum_capacity_bin_count(weights,capacity)`。$N\le22$（超過は `length_error`）。単品で容量超なら `nullopt`。重量 0 の品だけの非空入力も 1 袋。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/UnorderedCapacityBins.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_capacity_bin_count(A{2,2,2,2,2,2},6)==2);
}
~~~

## 正当性と計算量

任意の詰め方は、袋ごとに並べた品物の追加順として表せる。使用済み集合に対して (既に開いた袋数, 最後の袋の使用量) の辞書順最小を持てば、どの次の品の追加でも劣らない。空きがあれば最後に入れ、無ければ新袋に入れる。2 個限定のボート用貪欲とは異なり袋内個数を制限しない。

品数 $N$ として時間 $O(N2^N)$、追加空間 $O(2^N)$。
