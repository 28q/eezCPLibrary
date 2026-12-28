---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_32.cpp
    title: tests/multiset_expansion_32.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_32_samples.cpp
    title: tests/multiset_expansion_32_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PerPeriodPriceMenuInventory.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PerPeriodPriceMenuInventory.hpp
  bundledCode: "#line 2 \"daily/algorithm/PerPeriodPriceMenuInventory.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PerPeriodPriceMenuInventory.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <set>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct PeriodPricingPlan {\n    std::uint64_t revenue;\n    std::vector<std::size_t>\
    \ choice;\n};\ninline PeriodPricingPlan per_period_price_menu_inventory(\n   \
    \ unsigned stock, const std::vector<std::vector<std::pair<std::uint32_t, std::uint32_t>>>\
    \ &menus) {\n    using U = std::uint64_t;\n    if (menus.empty())\n        return\
    \ {0, {}};\n    if (stock > 1000000)\n        throw std::length_error(\"inventory\"\
    );\n    std::size_t work = 0;\n    for (const auto &v : menus) {\n        if (v.empty())\n\
    \            throw std::invalid_argument(\"empty price menu\");\n        if (v.size()\
    \ > 50000000ULL / (stock + 1) - work)\n            throw std::length_error(\"\
    price trials\");\n        work += v.size();\n        std::set<std::uint32_t> seen;\n\
    \        for (auto [p, d] : v) {\n            (void)d;\n            if (!seen.insert(p).second)\n\
    \                throw std::invalid_argument(\"duplicate price\");\n        }\n\
    \    }\n    if (menus.size() > 5000000ULL / (stock + 1))\n        throw std::length_error(\"\
    price states\");\n    std::vector<U> dp(stock + 1), next(stock + 1);\n    std::vector<std::vector<std::size_t>>\
    \ take(menus.size(), std::vector<std::size_t>(stock + 1));\n    for (auto w =\
    \ menus.size(); w-- > 0;) {\n        for (unsigned i = 0; i <= stock; ++i) {\n\
    \            U best = 0;\n            std::size_t j = 0;\n            for (std::size_t\
    \ k = 0; k < menus[w].size(); ++k) {\n                auto [p, d] = menus[w][k];\n\
    \                auto x = std::min<std::uint32_t>(i, d);\n                U t\
    \ = U(x) * p + dp[i - x];\n                if (t > best || (t == best && p < menus[w][j].first))\
    \ {\n                    best = t;\n                    j = k;\n             \
    \   }\n            }\n            next[i] = best;\n            take[w][i] = j;\n\
    \        }\n        dp.swap(next);\n    }\n    PeriodPricingPlan z{dp[stock],\
    \ {}};\n    for (std::size_t w = 0; w < menus.size(); ++w) {\n        auto j =\
    \ take[w][stock];\n        z.choice.push_back(j);\n        stock -= std::min<std::uint32_t>(stock,\
    \ menus[w][j].second);\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PerPeriodPriceMenuInventory.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PerPeriodPriceMenuInventory.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <set>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct PeriodPricingPlan {\n    std::uint64_t revenue;\n    std::vector<std::size_t>\
    \ choice;\n};\ninline PeriodPricingPlan per_period_price_menu_inventory(\n   \
    \ unsigned stock, const std::vector<std::vector<std::pair<std::uint32_t, std::uint32_t>>>\
    \ &menus) {\n    using U = std::uint64_t;\n    if (menus.empty())\n        return\
    \ {0, {}};\n    if (stock > 1000000)\n        throw std::length_error(\"inventory\"\
    );\n    std::size_t work = 0;\n    for (const auto &v : menus) {\n        if (v.empty())\n\
    \            throw std::invalid_argument(\"empty price menu\");\n        if (v.size()\
    \ > 50000000ULL / (stock + 1) - work)\n            throw std::length_error(\"\
    price trials\");\n        work += v.size();\n        std::set<std::uint32_t> seen;\n\
    \        for (auto [p, d] : v) {\n            (void)d;\n            if (!seen.insert(p).second)\n\
    \                throw std::invalid_argument(\"duplicate price\");\n        }\n\
    \    }\n    if (menus.size() > 5000000ULL / (stock + 1))\n        throw std::length_error(\"\
    price states\");\n    std::vector<U> dp(stock + 1), next(stock + 1);\n    std::vector<std::vector<std::size_t>>\
    \ take(menus.size(), std::vector<std::size_t>(stock + 1));\n    for (auto w =\
    \ menus.size(); w-- > 0;) {\n        for (unsigned i = 0; i <= stock; ++i) {\n\
    \            U best = 0;\n            std::size_t j = 0;\n            for (std::size_t\
    \ k = 0; k < menus[w].size(); ++k) {\n                auto [p, d] = menus[w][k];\n\
    \                auto x = std::min<std::uint32_t>(i, d);\n                U t\
    \ = U(x) * p + dp[i - x];\n                if (t > best || (t == best && p < menus[w][j].first))\
    \ {\n                    best = t;\n                    j = k;\n             \
    \   }\n            }\n            next[i] = best;\n            take[w][i] = j;\n\
    \        }\n        dp.swap(next);\n    }\n    PeriodPricingPlan z{dp[stock],\
    \ {}};\n    for (std::size_t w = 0; w < menus.size(); ++w) {\n        auto j =\
    \ take[w][stock];\n        z.choice.push_back(j);\n        stock -= std::min<std::uint32_t>(stock,\
    \ menus[w][j].second);\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PerPeriodPriceMenuInventory.hpp
  requiredBy:
  - tests/multiset_expansion_32_samples.cpp
  - tests/multiset_expansion_32.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PerPeriodPriceMenuInventory.hpp
layout: document
title: "\u5404\u9031\u306B\u4FA1\u683C\u3068\u9700\u8981\u306E\u9078\u629E\u80A2\u304C\
  \u3042\u308B\u3068\u304D\u3001\u58F2\u4E0A\u3092\u6700\u5927\u306B\u3059\u308B\u4FA1\
  \u683C\u5217\u3092\u6C42\u3081\u308B"
---

初期在庫と、各期に選べる(価格,需要)が与えられる。毎期一つ選び、在庫と需要の小さい方だけ即時に販売する。在庫追加はない。 最大総売上と各期の選択番号を返す。同額なら価格列を辞書順最小にする。同じ期の同価候補では、以降の同点を避けるため価格重複は認めない。

## API

`per_period_price_menu_inventory(stock,menus)`。各期の価格は相異なる非負32ビット。状態数・試行数に上限がある。選択番号は0始まり。

~~~cpp
#include "daily/algorithm/PerPeriodPriceMenuInventory.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::pair<std::uint32_t,std::uint32_t>>>m{ { {5,2},{1,0} },{ {9,1} } };auto z=per_period_price_menu_inventory(2,m);assert(z.revenue==10 && z.choice[0]==0);
}
~~~

## 正当性と計算量

最後の期から、残在庫ごとの最大将来収入を更新する。価格を決めた後の販売量は一意なので、即時収入と残量状態での最適値の和を比較すればよい。収入同点なら先頭価格の安い選択で辞書順を確定する。

在庫 $S$、期数 $W$、全候補数 $K$ に対して時間 $O((S+1)K+K\log(K+2))$、空間 $O((S+1)(W+1)+K)$。
