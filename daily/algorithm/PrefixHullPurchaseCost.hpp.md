---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_28.cpp
    title: tests/multiset_expansion_28.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_28_samples.cpp
    title: tests/multiset_expansion_28_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixHullPurchaseCost.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixHullPurchaseCost.hpp
  bundledCode: "#line 2 \"daily/algorithm/PrefixHullPurchaseCost.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixHullPurchaseCost.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct HullPurchaseOffer\
    \ {\n    std::int32_t left, right;\n    std::uint32_t price;\n};\nstruct HullPurchasePlan\
    \ {\n    std::uint64_t cost;\n    std::size_t first, second;\n};\ninline std::vector<HullPurchasePlan>\
    \ prefix_hull_purchase_cost(std::span<const HullPurchaseOffer> items) {\n    using\
    \ U = std::uint64_t;\n    std::int32_t l = 0, r = 0;\n    std::size_t a = 0, b\
    \ = 0;\n    std::optional<std::size_t> whole;\n    std::vector<HullPurchasePlan>\
    \ res;\n    for (std::size_t i = 0; i < items.size(); ++i) {\n        auto [x,\
    \ y, c] = items[i];\n        if (x > y)\n            throw std::invalid_argument(\"\
    backwards interval\");\n        if (!i || x < l) {\n            l = x;\n     \
    \       a = i;\n            whole.reset();\n        }\n        if (!i || y > r)\
    \ {\n            r = y;\n            b = i;\n            whole.reset();\n    \
    \    }\n        if (x == l && c < items[a].price)\n            a = i;\n      \
    \  if (y == r && c < items[b].price)\n            b = i;\n        if (x == l &&\
    \ y == r && (!whole || c < items[*whole].price))\n            whole = i;\n   \
    \     HullPurchasePlan z{U(items[a].price) + items[b].price, a, b};\n        if\
    \ (whole && items[*whole].price <= z.cost)\n            z = {items[*whole].price,\
    \ *whole, *whole};\n        res.push_back(z);\n    }\n    return res;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixHullPurchaseCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixHullPurchaseCost.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct HullPurchaseOffer\
    \ {\n    std::int32_t left, right;\n    std::uint32_t price;\n};\nstruct HullPurchasePlan\
    \ {\n    std::uint64_t cost;\n    std::size_t first, second;\n};\ninline std::vector<HullPurchasePlan>\
    \ prefix_hull_purchase_cost(std::span<const HullPurchaseOffer> items) {\n    using\
    \ U = std::uint64_t;\n    std::int32_t l = 0, r = 0;\n    std::size_t a = 0, b\
    \ = 0;\n    std::optional<std::size_t> whole;\n    std::vector<HullPurchasePlan>\
    \ res;\n    for (std::size_t i = 0; i < items.size(); ++i) {\n        auto [x,\
    \ y, c] = items[i];\n        if (x > y)\n            throw std::invalid_argument(\"\
    backwards interval\");\n        if (!i || x < l) {\n            l = x;\n     \
    \       a = i;\n            whole.reset();\n        }\n        if (!i || y > r)\
    \ {\n            r = y;\n            b = i;\n            whole.reset();\n    \
    \    }\n        if (x == l && c < items[a].price)\n            a = i;\n      \
    \  if (y == r && c < items[b].price)\n            b = i;\n        if (x == l &&\
    \ y == r && (!whole || c < items[*whole].price))\n            whole = i;\n   \
    \     HullPurchasePlan z{U(items[a].price) + items[b].price, a, b};\n        if\
    \ (whole && items[*whole].price <= z.cost)\n            z = {items[*whole].price,\
    \ *whole, *whole};\n        res.push_back(z);\n    }\n    return res;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PrefixHullPurchaseCost.hpp
  requiredBy:
  - tests/multiset_expansion_28.cpp
  - tests/multiset_expansion_28_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PrefixHullPurchaseCost.hpp
layout: document
title: "\u533A\u9593\u5546\u54C1\u306E\u51F8\u5305\u5185\u304C\u7121\u6599\u306B\u306A\
  \u308B\u3068\u304D\u3001\u5404\u5165\u8377\u63A5\u982D\u8F9E\u3067\u5168\u7BC4\u56F2\
  \u3092\u5F97\u308B\u6700\u5C0F\u8CBB\u7528\u3092\u6C42\u3081\u308B"
---

閉区間と価格を持つ商品が順に入荷する。購入した区間の最左点と最右点の間は全て無料で手に入る。 各接頭辞について獲得範囲を最大にし、そのための最小費用と購入すべき高々二件の番号を返す。

## API

`prefix_hull_purchase_cost(items)`。端点は符号付き32ビット、価格は非負32ビット。結果の同じ番号二つは一件購入を表す。

~~~cpp
#include "daily/algorithm/PrefixHullPurchaseCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<HullPurchaseOffer> a{ {2,4,20},{7,8,22},{2,8,38} }; auto z=prefix_hull_purchase_cost(a);assert(z[1].cost==42 && z[2].cost==38);
}
~~~

## 正当性と計算量

最大範囲には現在の左端・右端がともに必要であり、中間の商品は不要。両端を一件で含む最安商品と、各端を別々に覆う最安二件の合計を比較する。新しい端が出た場合、これまでの両端商品候補を無効にする。

時間 $O(N)$、出力以外の空間 $O(1)$。
