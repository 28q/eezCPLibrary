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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentSetupPaybackDay.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentSetupPaybackDay.hpp
  bundledCode: "#line 2 \"daily/algorithm/IndependentSetupPaybackDay.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentSetupPaybackDay.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct SetupPayback {\n    std::uint64_t\
    \ day;\n    std::vector<std::size_t> lines;\n};\ninline std::optional<SetupPayback>\n\
    independent_setup_payback_day(std::span<const std::pair<std::uint32_t, std::uint32_t>>\
    \ lines,\n                              std::uint64_t goal) {\n    using U = std::uint64_t;\n\
    \    if (goal > 1000000000000000000ULL)\n        throw std::out_of_range(\"target\"\
    );\n    if (!goal)\n        return SetupPayback{0, {}};\n    auto ceilq = [](U\
    \ a, U b) { return a / b + (a % b != 0); };\n    U h = std::numeric_limits<U>::max();\n\
    \    for (auto [p, c] : lines)\n        if (p)\n            h = std::min(h, ceilq(goal\
    \ + c, p));\n    if (h == std::numeric_limits<U>::max())\n        return std::nullopt;\n\
    \    auto enough = [&](U d) {\n        auto need = goal;\n        for (auto [p,\
    \ c] : lines)\n            if (p && d > c / p) {\n                if (d >= ceilq(need\
    \ + c, p))\n                    return true;\n                need -= d * p -\
    \ c;\n            }\n        return false;\n    };\n    U l = 1;\n    while (l\
    \ < h) {\n        auto m = l + (h - l) / 2;\n        if (enough(m))\n        \
    \    h = m;\n        else\n            l = m + 1;\n    }\n    SetupPayback z{l,\
    \ {}};\n    for (std::size_t i = 0; i < lines.size(); ++i) {\n        auto [p,\
    \ c] = lines[i];\n        if (p && l > c / p)\n            z.lines.push_back(i);\n\
    \    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentSetupPaybackDay.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentSetupPaybackDay.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct SetupPayback {\n    std::uint64_t\
    \ day;\n    std::vector<std::size_t> lines;\n};\ninline std::optional<SetupPayback>\n\
    independent_setup_payback_day(std::span<const std::pair<std::uint32_t, std::uint32_t>>\
    \ lines,\n                              std::uint64_t goal) {\n    using U = std::uint64_t;\n\
    \    if (goal > 1000000000000000000ULL)\n        throw std::out_of_range(\"target\"\
    );\n    if (!goal)\n        return SetupPayback{0, {}};\n    auto ceilq = [](U\
    \ a, U b) { return a / b + (a % b != 0); };\n    U h = std::numeric_limits<U>::max();\n\
    \    for (auto [p, c] : lines)\n        if (p)\n            h = std::min(h, ceilq(goal\
    \ + c, p));\n    if (h == std::numeric_limits<U>::max())\n        return std::nullopt;\n\
    \    auto enough = [&](U d) {\n        auto need = goal;\n        for (auto [p,\
    \ c] : lines)\n            if (p && d > c / p) {\n                if (d >= ceilq(need\
    \ + c, p))\n                    return true;\n                need -= d * p -\
    \ c;\n            }\n        return false;\n    };\n    U l = 1;\n    while (l\
    \ < h) {\n        auto m = l + (h - l) / 2;\n        if (enough(m))\n        \
    \    h = m;\n        else\n            l = m + 1;\n    }\n    SetupPayback z{l,\
    \ {}};\n    for (std::size_t i = 0; i < lines.size(); ++i) {\n        auto [p,\
    \ c] = lines[i];\n        if (p && l > c / p)\n            z.lines.push_back(i);\n\
    \    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IndependentSetupPaybackDay.hpp
  requiredBy:
  - tests/multiset_expansion_32_samples.cpp
  - tests/multiset_expansion_32.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IndependentSetupPaybackDay.hpp
layout: document
title: "\u958B\u59CB\u8CBB\u7528\u3068\u65E5\u7523\u3092\u6301\u3064\u72EC\u7ACB\u306A\
  \u751F\u7523\u30E9\u30A4\u30F3\u3067\u3001\u6B63\u5473\u306E\u76EE\u6A19\u91CF\u306B\
  \u9054\u3059\u308B\u6700\u521D\u306E\u65E5\u3092\u6C42\u3081\u308B"
---

各ラインは初日に一度だけ開始費用を払い、以後毎日決まった数量を生産する。任意の組合せを並行稼働でき、開始費用は最終産出から差し引く。 正味産出の目標に達する最短日数と、その日に正の寄与を持つライン番号を返す。達成不能なら解なし。

## API

`independent_setup_payback_day(lines,goal)`。各ラインは(日産,開始費用)の非負32ビット整数、目標は $10^{18}$ 以下。目標0の解は0日。

~~~cpp
#include "daily/algorithm/IndependentSetupPaybackDay.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>>a{ {2,2},{3,2} };auto z=independent_setup_payback_day(a,6);assert(z && z->day==2 && z->lines.size()==2);
}
~~~

## 正当性と計算量

日数 $d$ を固定すると、各ラインの正味産出は独立し、正のものだけ採用するのが最適。合計は日数について単調。残り目標を一つで達成できるかは除算で先に検査するので、総産出の大きい場合も積はあふれない。

ライン数 $N$、単独達成の最短時間上界 $H$ で時間 $O(N\log(H+2))$、空間 $O(N)$。
