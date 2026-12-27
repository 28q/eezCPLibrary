---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_22.cpp
    title: tests/multiset_expansion_22.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_22_samples.cpp
    title: tests/multiset_expansion_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SharedChargerSurvival.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedChargerSurvival.hpp
  bundledCode: "#line 2 \"daily/algorithm/SharedChargerSurvival.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedChargerSurvival.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t>\nshared_charger_survival(std::span<const\
    \ std::pair<std::uint64_t, std::uint32_t>> devices, unsigned steps) {\n    using\
    \ U = std::uint64_t;\n    if (steps > 1000000)\n        throw std::length_error(\"\
    charger step limit\");\n    U hi = 0;\n    for (auto [a, b] : devices) {\n   \
    \     U need = U(b) * steps;\n        if (need > a)\n            hi = std::max(hi,\
    \ need - a);\n    }\n    if (!hi)\n        return 0;\n    auto ok = [&](U p) {\n\
    \        std::vector<unsigned> deadlines(steps);\n        unsigned jobs = 0;\n\
    \        for (auto [avail, b] : devices) {\n            U need = U(b) * steps;\n\
    \            while (avail < need) {\n                if (!p || ++jobs > steps)\n\
    \                    return false;\n                ++deadlines[avail / b];\n\
    \                avail += p;\n            }\n        }\n        unsigned count\
    \ = 0;\n        for (unsigned t = 0; t < steps; ++t) {\n            count += deadlines[t];\n\
    \            if (count > t + 1)\n                return false;\n        }\n  \
    \      return true;\n    };\n    if (!ok(hi))\n        return std::nullopt;\n\
    \    U lo = 0;\n    while (hi - lo > 1) {\n        auto m = (hi + lo) / 2;\n \
    \       if (ok(m))\n            hi = m;\n        else\n            lo = m;\n \
    \   }\n    return hi;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedChargerSurvival.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SharedChargerSurvival.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t>\nshared_charger_survival(std::span<const\
    \ std::pair<std::uint64_t, std::uint32_t>> devices, unsigned steps) {\n    using\
    \ U = std::uint64_t;\n    if (steps > 1000000)\n        throw std::length_error(\"\
    charger step limit\");\n    U hi = 0;\n    for (auto [a, b] : devices) {\n   \
    \     U need = U(b) * steps;\n        if (need > a)\n            hi = std::max(hi,\
    \ need - a);\n    }\n    if (!hi)\n        return 0;\n    auto ok = [&](U p) {\n\
    \        std::vector<unsigned> deadlines(steps);\n        unsigned jobs = 0;\n\
    \        for (auto [avail, b] : devices) {\n            U need = U(b) * steps;\n\
    \            while (avail < need) {\n                if (!p || ++jobs > steps)\n\
    \                    return false;\n                ++deadlines[avail / b];\n\
    \                avail += p;\n            }\n        }\n        unsigned count\
    \ = 0;\n        for (unsigned t = 0; t < steps; ++t) {\n            count += deadlines[t];\n\
    \            if (count > t + 1)\n                return false;\n        }\n  \
    \      return true;\n    };\n    if (!ok(hi))\n        return std::nullopt;\n\
    \    U lo = 0;\n    while (hi - lo > 1) {\n        auto m = (hi + lo) / 2;\n \
    \       if (ok(m))\n            hi = m;\n        else\n            lo = m;\n \
    \   }\n    return hi;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SharedChargerSurvival.hpp
  requiredBy:
  - tests/multiset_expansion_22.cpp
  - tests/multiset_expansion_22_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SharedChargerSurvival.hpp
layout: document
title: "\u6BCE\u5206\u4E00\u53F0\u3060\u3051\u88DC\u5145\u3067\u304D\u308B\u96FB\u6E90\
  \u3067\u3001\u5168\u7AEF\u672B\u304C\u89B3\u6E2C\u6642\u523B\u307E\u3067\u52D5\u304F\
  \u6700\u5C0F\u51FA\u529B\u3092\u6C42\u3081\u308B"
---

各端末は初期充電と毎分消費量を持つ。毎分、全端末が電力を消費する前に、選んだ高々一台へ固定量だけ補充できる。指定回数の消費直後まで全端末の残量を非負にする。 実現可能な最小の一回補充量を返し、出力をいくら上げても不可能なら解なし。

## API

`shared_charger_survival(devices,steps)`。各端末は64ビット初期量・32ビット毎分消費、ステップ上限100万。CF1132Dの $K$ 分は最終開始時点までなので $steps=K-1$。

~~~cpp
#include "daily/algorithm/SharedChargerSurvival.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint64_t,std::uint32_t>> a{ {0,2},{3,1} }; assert(shared_charger_survival(a,3)==2);
}
~~~

## 正当性と計算量

出力 $P$ である端末の第 $j+1$ 回の補充が必要な最終スロットは0始まりで $\lfloor(a_i+jP)/b_i\rfloor$。必要補充を単位時間の期限付き仕事として、期限 $t$ までの件数が $t+1$ 以下かを調べれば必要十分。同一端末の期限は非減少で丸め同率でも先から割当可能。件数が全ステップ数を超えたら列挙を打ち切る。最小出力を二分探索する。

端末数 $N$、ステップ数 $T$、最大消費 $B$ として時間 $O((N+T)\log(TB+2))$、空間 $O(T)$。
