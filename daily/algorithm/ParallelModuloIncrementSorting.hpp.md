---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_10.cpp
    title: tests/sequence_transforms/range_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelModuloIncrementSorting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelModuloIncrementSorting.hpp
  bundledCode: "#line 2 \"daily/algorithm/ParallelModuloIncrementSorting.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelModuloIncrementSorting.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\nstruct ModuloIncrementPlan\
    \ {\n    int rounds;\n    std::vector<int> uses, result;\n};\n// In each round\
    \ increment any subset of entries by 1 mod M. Make P nondecreasing.\ninline std::optional<ModuloIncrementPlan>\
    \ parallel_modulo_increment_sorting(std::span<const int> p,\n                \
    \                                                            int mod) {\n    if\
    \ (mod <= 0)\n        return std::nullopt;\n    for (int x : p)\n        if (x\
    \ < 0 || x >= mod)\n            return std::nullopt;\n    auto check = [&](int\
    \ k, std::vector<int> *out) {\n        int prev = 0;\n        for (int x : p)\
    \ {\n            const auto far = std::int64_t(x) + k;\n            if (x <= prev)\
    \ {\n                if (far < prev)\n                    return false;\n    \
    \        } else if (far < std::int64_t(mod) + prev)\n                prev = x;\n\
    \            if (out)\n                out->push_back(prev);\n        }\n    \
    \    return true;\n    };\n    int lo = 0, hi = mod - 1;\n    while (lo < hi)\
    \ {\n        int mid = lo + (hi - lo) / 2;\n        if (check(mid, nullptr))\n\
    \            hi = mid;\n        else\n            lo = mid + 1;\n    }\n    ModuloIncrementPlan\
    \ out{lo, {}, {}};\n    check(lo, &out.result);\n    for (std::size_t i = 0; i\
    \ < p.size(); ++i) {\n        const auto d = std::int64_t(out.result[i]) - p[i];\n\
    \        out.uses.push_back(int(d < 0 ? d + mod : d));\n    }\n    return out;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelModuloIncrementSorting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelModuloIncrementSorting.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\nstruct ModuloIncrementPlan\
    \ {\n    int rounds;\n    std::vector<int> uses, result;\n};\n// In each round\
    \ increment any subset of entries by 1 mod M. Make P nondecreasing.\ninline std::optional<ModuloIncrementPlan>\
    \ parallel_modulo_increment_sorting(std::span<const int> p,\n                \
    \                                                            int mod) {\n    if\
    \ (mod <= 0)\n        return std::nullopt;\n    for (int x : p)\n        if (x\
    \ < 0 || x >= mod)\n            return std::nullopt;\n    auto check = [&](int\
    \ k, std::vector<int> *out) {\n        int prev = 0;\n        for (int x : p)\
    \ {\n            const auto far = std::int64_t(x) + k;\n            if (x <= prev)\
    \ {\n                if (far < prev)\n                    return false;\n    \
    \        } else if (far < std::int64_t(mod) + prev)\n                prev = x;\n\
    \            if (out)\n                out->push_back(prev);\n        }\n    \
    \    return true;\n    };\n    int lo = 0, hi = mod - 1;\n    while (lo < hi)\
    \ {\n        int mid = lo + (hi - lo) / 2;\n        if (check(mid, nullptr))\n\
    \            hi = mid;\n        else\n            lo = mid + 1;\n    }\n    ModuloIncrementPlan\
    \ out{lo, {}, {}};\n    check(lo, &out.result);\n    for (std::size_t i = 0; i\
    \ < p.size(); ++i) {\n        const auto d = std::int64_t(out.result[i]) - p[i];\n\
    \        out.uses.push_back(int(d < 0 ? d + mod : d));\n    }\n    return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ParallelModuloIncrementSorting.hpp
  requiredBy:
  - tests/sequence_transforms/range_10.cpp
  timestamp: '2026-12-25 02:39:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParallelModuloIncrementSorting.hpp
layout: document
title: "\u4EFB\u610F\u90E8\u5206\u96C6\u5408\u3078\u306E\u540C\u6642 mod \u52A0\u7B97\
  \u3067\u975E\u6E1B\u5C11\u5217\u306B\u3059\u308B"
---

一ラウンドに選んだ全ての点を 1 ずつ M を法として増加させ、列 P を非減少にする。 最短ラウンド数・各点の増加回数・完成列。

## API

`eez::daily::parallel_modulo_increment_sorting(p,mod)`

0≤P[i]<M、M>0。出力 uses[i] 回だけ最初のラウンドから各点を増やせばよい。不正値は std::nullopt。

**計算量：** $O(N\log(M+1))$ 時間、出力込み $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ParallelModuloIncrementSorting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,0,2};
    auto a=parallel_modulo_increment_sorting(p,4);
    assert(a && a->rounds==1 && a->uses[0]==1);
}
~~~

## 成立する理由

k ラウンドなら各位置の候補は x から時計回りに k 個進むまでの円弧。左から直前値以上の最小候補を選べば、後続の選択肢を最も多く残せる。折り返し部分を含むときだけ x より小さい値を選べることに注意して、この線形判定で k を二分探索する。
