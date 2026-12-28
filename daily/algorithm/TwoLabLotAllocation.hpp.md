---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_30.cpp
    title: tests/multiset_expansion_30.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_30_samples.cpp
    title: tests/multiset_expansion_30_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoLabLotAllocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoLabLotAllocation.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoLabLotAllocation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoLabLotAllocation.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct LaboratoryLot {\n    std::vector<std::uint32_t> first, second;\n};\n\
    struct LaboratorySplitPlan {\n    std::uint64_t price;\n    std::vector<unsigned>\
    \ first_counts;\n};\ninline std::optional<LaboratorySplitPlan> two_lab_lot_allocation(std::span<const\
    \ LaboratoryLot> lots,\n                                                     \
    \            unsigned first_quota) {\n    using U = std::uint64_t;\n    if (lots.size()\
    \ > 1000)\n        throw std::length_error(\"lots\");\n    unsigned n = 0;\n \
    \   for (const auto &lot : lots) {\n        if (lot.first.empty() || lot.first.size()\
    \ != lot.second.size())\n            throw std::invalid_argument(\"price menus\"\
    );\n        if (lot.first.size() - 1 > 3000 - n)\n            throw std::length_error(\"\
    samples\");\n        n += static_cast<unsigned>(lot.first.size() - 1);\n    }\n\
    \    if (first_quota > n)\n        return std::nullopt;\n    auto inf = std::numeric_limits<U>::max();\n\
    \    std::vector<U> d(first_quota + 1, inf);\n    std::vector<std::vector<unsigned>>\
    \ pred(lots.size(), std::vector<unsigned>(first_quota + 1));\n    d[0] = 0;\n\
    \    for (std::size_t i = 0; i < lots.size(); ++i) {\n        std::vector<U> e(first_quota\
    \ + 1, inf);\n        auto &l = lots[i];\n        unsigned m = static_cast<unsigned>(l.first.size()\
    \ - 1);\n        for (unsigned t = 0; t <= first_quota; ++t)\n            if (d[t]\
    \ != inf)\n                for (unsigned y = 0; y <= m && y <= first_quota - t;\
    \ ++y) {\n                    auto price = d[t] + l.first[y] + l.second[m - y];\n\
    \                    if (price < e[t + y]) {\n                        e[t + y]\
    \ = price;\n                        pred[i][t + y] = y;\n                    }\n\
    \                }\n        d.swap(e);\n    }\n    LaboratorySplitPlan z{d[first_quota],\
    \ std::vector<unsigned>(lots.size())};\n    auto t = first_quota;\n    for (auto\
    \ i = lots.size(); i--;) {\n        auto y = pred[i][t];\n        z.first_counts[i]\
    \ = y;\n        t -= y;\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoLabLotAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoLabLotAllocation.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct LaboratoryLot {\n    std::vector<std::uint32_t> first, second;\n};\n\
    struct LaboratorySplitPlan {\n    std::uint64_t price;\n    std::vector<unsigned>\
    \ first_counts;\n};\ninline std::optional<LaboratorySplitPlan> two_lab_lot_allocation(std::span<const\
    \ LaboratoryLot> lots,\n                                                     \
    \            unsigned first_quota) {\n    using U = std::uint64_t;\n    if (lots.size()\
    \ > 1000)\n        throw std::length_error(\"lots\");\n    unsigned n = 0;\n \
    \   for (const auto &lot : lots) {\n        if (lot.first.empty() || lot.first.size()\
    \ != lot.second.size())\n            throw std::invalid_argument(\"price menus\"\
    );\n        if (lot.first.size() - 1 > 3000 - n)\n            throw std::length_error(\"\
    samples\");\n        n += static_cast<unsigned>(lot.first.size() - 1);\n    }\n\
    \    if (first_quota > n)\n        return std::nullopt;\n    auto inf = std::numeric_limits<U>::max();\n\
    \    std::vector<U> d(first_quota + 1, inf);\n    std::vector<std::vector<unsigned>>\
    \ pred(lots.size(), std::vector<unsigned>(first_quota + 1));\n    d[0] = 0;\n\
    \    for (std::size_t i = 0; i < lots.size(); ++i) {\n        std::vector<U> e(first_quota\
    \ + 1, inf);\n        auto &l = lots[i];\n        unsigned m = static_cast<unsigned>(l.first.size()\
    \ - 1);\n        for (unsigned t = 0; t <= first_quota; ++t)\n            if (d[t]\
    \ != inf)\n                for (unsigned y = 0; y <= m && y <= first_quota - t;\
    \ ++y) {\n                    auto price = d[t] + l.first[y] + l.second[m - y];\n\
    \                    if (price < e[t + y]) {\n                        e[t + y]\
    \ = price;\n                        pred[i][t + y] = y;\n                    }\n\
    \                }\n        d.swap(e);\n    }\n    LaboratorySplitPlan z{d[first_quota],\
    \ std::vector<unsigned>(lots.size())};\n    auto t = first_quota;\n    for (auto\
    \ i = lots.size(); i--;) {\n        auto y = pred[i][t];\n        z.first_counts[i]\
    \ = y;\n        t -= y;\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoLabLotAllocation.hpp
  requiredBy:
  - tests/multiset_expansion_30_samples.cpp
  - tests/multiset_expansion_30.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoLabLotAllocation.hpp
layout: document
title: "\u30ED\u30C3\u30C8\u5225\u306E\u975E\u7DDA\u5F62\u691C\u67FB\u6599\u306E\u4E0B\
  \u3067\u4E8C\u3064\u306E\u691C\u67FB\u6240\u306E\u6B63\u78BA\u306A\u51E6\u7406\u500B\
  \u6570\u3092\u6E80\u305F\u3059"
---

各現場の検体を二つの検査所に振り分ける。各現場・各検査所では、検体個数ごとの合計検査料が表で与えられる。 第一検査所へちょうど指定個数を送り残りを第二へ送る最小費用と、現場別の個数を返す。

## API

`two_lab_lot_allocation(lots,first_quota)`。各lotは第一・第二料金表で、同じ長さの添字0からロット個数まで（0個料金も表どおり）。総検体数3000以下、現場数1000以下。

~~~cpp
#include "daily/algorithm/TwoLabLotAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<LaboratoryLot>a{ { {0,5,6},{0,8,9} },{ {0,2},{0,3} } };auto z=two_lab_lot_allocation(a,2);assert(z->price==9);
}
~~~

## 正当性と計算量

これまで第一へ送った個数が同じ配分からは同じ残りメニューを使える。現場の全分け方を試す個数DPを行い、最安の分岐を保存して現場別内訳を逆算する。

総検体数 $T$、現場数 $N$、第一定員 $Q$ として時間 $O((T+N)(Q+1))$、証人を含む空間 $O(N(Q+1))$。
