---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_24.cpp
    title: tests/multiset_expansion_24.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_24_samples.cpp
    title: tests/multiset_expansion_24_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneItemPerBoxRelocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneItemPerBoxRelocation.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneItemPerBoxRelocation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneItemPerBoxRelocation.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct BoxRelocationPlan\
    \ {\n    std::uint64_t cost;\n    std::vector<std::pair<std::size_t, std::size_t>>\
    \ moves;\n};\ninline BoxRelocationPlan\none_item_per_box_relocation(std::span<const\
    \ std::pair<std::size_t, std::uint32_t>> a) {\n    auto n = a.size();\n    if\
    \ (n > 1000000)\n        throw std::length_error(\"box count\");\n    std::vector<std::size_t>\
    \ keep(n, n), empty;\n    for (std::size_t i = 0; i < n; ++i) {\n        auto\
    \ [b, c] = a[i];\n        if (b >= n)\n            throw std::out_of_range(\"\
    box\");\n        if (keep[b] == n || a[keep[b]].second < c)\n            keep[b]\
    \ = i;\n    }\n    for (std::size_t i = 0; i < n; ++i)\n        if (keep[i] ==\
    \ n)\n            empty.push_back(i);\n    BoxRelocationPlan z{0, {}};\n    for\
    \ (std::size_t i = 0; i < n; ++i)\n        if (keep[a[i].first] != i) {\n    \
    \        z.cost += a[i].second;\n            z.moves.emplace_back(i, empty.back());\n\
    \            empty.pop_back();\n        }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneItemPerBoxRelocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneItemPerBoxRelocation.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct BoxRelocationPlan\
    \ {\n    std::uint64_t cost;\n    std::vector<std::pair<std::size_t, std::size_t>>\
    \ moves;\n};\ninline BoxRelocationPlan\none_item_per_box_relocation(std::span<const\
    \ std::pair<std::size_t, std::uint32_t>> a) {\n    auto n = a.size();\n    if\
    \ (n > 1000000)\n        throw std::length_error(\"box count\");\n    std::vector<std::size_t>\
    \ keep(n, n), empty;\n    for (std::size_t i = 0; i < n; ++i) {\n        auto\
    \ [b, c] = a[i];\n        if (b >= n)\n            throw std::out_of_range(\"\
    box\");\n        if (keep[b] == n || a[keep[b]].second < c)\n            keep[b]\
    \ = i;\n    }\n    for (std::size_t i = 0; i < n; ++i)\n        if (keep[i] ==\
    \ n)\n            empty.push_back(i);\n    BoxRelocationPlan z{0, {}};\n    for\
    \ (std::size_t i = 0; i < n; ++i)\n        if (keep[a[i].first] != i) {\n    \
    \        z.cost += a[i].second;\n            z.moves.emplace_back(i, empty.back());\n\
    \            empty.pop_back();\n        }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OneItemPerBoxRelocation.hpp
  requiredBy:
  - tests/multiset_expansion_24_samples.cpp
  - tests/multiset_expansion_24.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneItemPerBoxRelocation.hpp
layout: document
title: "\u91CD\u3055\u306B\u5FDC\u3058\u305F\u79FB\u52D5\u8CBB\u3067\u3001\u5168\u7BB1\
  \u3092\u3061\u3087\u3046\u3069\u4E00\u500B\u5165\u308A\u306B\u6574\u3048\u308B"
---

品と箱は同数。各品の現在の箱と非負の移動費があり、任意の別箱へ動かす度に費用が掛かる。 全箱が一個入りになる最小費用と、移す品・移動先の組を返す。

## API

`one_item_per_box_relocation(items)`。箱番号は0始まり、費用は32ビット非負、100万品以下。

~~~cpp
#include "daily/algorithm/OneItemPerBoxRelocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::size_t,std::uint32_t>> a{ {0,5},{0,8},{1,10} }; assert(one_item_per_box_relocation(a).cost==5);
}
~~~

## 正当性と計算量

元から空でない各箱に残せる品は高々一個。各箱で移動費最大の品を残すと、残りの数は空箱数に等しく、一回ずつ別々の空箱へ移せる。したがって移動必須費用の下界と構成が一致する。

時間・空間 $O(N)$。
