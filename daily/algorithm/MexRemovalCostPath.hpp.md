---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_26.cpp
    title: tests/multiset_expansion_26.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_26_samples.cpp
    title: tests/multiset_expansion_26_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MexRemovalCostPath.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MexRemovalCostPath.hpp
  bundledCode: "#line 2 \"daily/algorithm/MexRemovalCostPath.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MexRemovalCostPath.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct MexRemovalPath {\n    std::uint64_t\
    \ cost;\n    std::vector<unsigned> exhausted;\n};\ninline MexRemovalPath mex_removal_cost_path(std::span<const\
    \ std::uint32_t> a) {\n    using U = std::uint64_t;\n    if (a.size() > 1000000)\n\
    \        throw std::length_error(\"mex count\");\n    std::vector<unsigned> f(a.size()\
    \ + 1);\n    for (auto v : a)\n        if (v < f.size())\n            ++f[v];\n\
    \    unsigned m = 0;\n    while (f[m])\n        ++m;\n    if (!m)\n        return\
    \ {0, {}};\n    struct Line {\n        U slope, base;\n        unsigned id;\n\
    \        U at(unsigned x) const { return slope * x + base; }\n    };\n    std::vector<std::optional<Line>>\
    \ tr(4 * std::size_t(m) + 4);\n    auto add = [&](auto &&rec, std::size_t i, unsigned\
    \ l, unsigned r, Line v) -> void {\n        if (!tr[i]) {\n            tr[i] =\
    \ v;\n            return;\n        }\n        auto t = l + (r - l) / 2;\n    \
    \    auto &old = *tr[i];\n        if (v.at(t) < old.at(t))\n            std::swap(v,\
    \ old);\n        if (l == r)\n            return;\n        if (v.at(l) < old.at(l))\n\
    \            rec(rec, 2 * i, l, t, v);\n        else if (v.at(r) < old.at(r))\n\
    \            rec(rec, 2 * i + 1, t + 1, r, v);\n    };\n    auto get = [&](unsigned\
    \ x) {\n        std::pair<U, unsigned> best{std::numeric_limits<U>::max(), 0};\n\
    \        unsigned l = 1, r = m;\n        std::size_t i = 1;\n        for (;;)\
    \ {\n            if (tr[i])\n                best = std::min(best, std::pair{tr[i]->at(x),\
    \ tr[i]->id});\n            if (l == r)\n                break;\n            auto\
    \ t = l + (r - l) / 2;\n            if (x <= t) {\n                i *= 2;\n \
    \               r = t;\n            } else {\n                i = 2 * i + 1;\n\
    \                l = t + 1;\n            }\n        }\n        return best;\n\
    \    };\n    std::vector<unsigned> parent(m + 1);\n    U cost = 0;\n    add(add,\
    \ 1, 1, m, {f[0] - 1, 0, 0});\n    for (unsigned x = 1; x <= m; ++x) {\n     \
    \   auto [val, j] = get(x);\n        cost = val;\n        parent[x] = j;\n   \
    \     if (x < m)\n            add(add, 1, 1, m, {f[x] - 1, U(x) + val, x});\n\
    \    }\n    MexRemovalPath z{cost, {}};\n    while (m) {\n        m = parent[m];\n\
    \        z.exhausted.push_back(m);\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MexRemovalCostPath.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MexRemovalCostPath.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct MexRemovalPath {\n    std::uint64_t\
    \ cost;\n    std::vector<unsigned> exhausted;\n};\ninline MexRemovalPath mex_removal_cost_path(std::span<const\
    \ std::uint32_t> a) {\n    using U = std::uint64_t;\n    if (a.size() > 1000000)\n\
    \        throw std::length_error(\"mex count\");\n    std::vector<unsigned> f(a.size()\
    \ + 1);\n    for (auto v : a)\n        if (v < f.size())\n            ++f[v];\n\
    \    unsigned m = 0;\n    while (f[m])\n        ++m;\n    if (!m)\n        return\
    \ {0, {}};\n    struct Line {\n        U slope, base;\n        unsigned id;\n\
    \        U at(unsigned x) const { return slope * x + base; }\n    };\n    std::vector<std::optional<Line>>\
    \ tr(4 * std::size_t(m) + 4);\n    auto add = [&](auto &&rec, std::size_t i, unsigned\
    \ l, unsigned r, Line v) -> void {\n        if (!tr[i]) {\n            tr[i] =\
    \ v;\n            return;\n        }\n        auto t = l + (r - l) / 2;\n    \
    \    auto &old = *tr[i];\n        if (v.at(t) < old.at(t))\n            std::swap(v,\
    \ old);\n        if (l == r)\n            return;\n        if (v.at(l) < old.at(l))\n\
    \            rec(rec, 2 * i, l, t, v);\n        else if (v.at(r) < old.at(r))\n\
    \            rec(rec, 2 * i + 1, t + 1, r, v);\n    };\n    auto get = [&](unsigned\
    \ x) {\n        std::pair<U, unsigned> best{std::numeric_limits<U>::max(), 0};\n\
    \        unsigned l = 1, r = m;\n        std::size_t i = 1;\n        for (;;)\
    \ {\n            if (tr[i])\n                best = std::min(best, std::pair{tr[i]->at(x),\
    \ tr[i]->id});\n            if (l == r)\n                break;\n            auto\
    \ t = l + (r - l) / 2;\n            if (x <= t) {\n                i *= 2;\n \
    \               r = t;\n            } else {\n                i = 2 * i + 1;\n\
    \                l = t + 1;\n            }\n        }\n        return best;\n\
    \    };\n    std::vector<unsigned> parent(m + 1);\n    U cost = 0;\n    add(add,\
    \ 1, 1, m, {f[0] - 1, 0, 0});\n    for (unsigned x = 1; x <= m; ++x) {\n     \
    \   auto [val, j] = get(x);\n        cost = val;\n        parent[x] = j;\n   \
    \     if (x < m)\n            add(add, 1, 1, m, {f[x] - 1, U(x) + val, x});\n\
    \    }\n    MexRemovalPath z{cost, {}};\n    while (m) {\n        m = parent[m];\n\
    \        z.exhausted.push_back(m);\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MexRemovalCostPath.hpp
  requiredBy:
  - tests/multiset_expansion_26.cpp
  - tests/multiset_expansion_26_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MexRemovalCostPath.hpp
layout: document
title: "\u4E00\u8981\u7D20\u3092\u53D6\u308A\u9664\u3044\u305F\u5F8C\u306EMEX\u3092\
  \u6BCE\u56DE\u652F\u6255\u3046\u3068\u304D\u3001\u888B\u3092\u7A7A\u306B\u3059\u308B\
  \u6700\u5C0F\u8CBB\u7528\u3092\u6C42\u3081\u308B"
---

非負整数の袋から一つ取り除くたび、取り除いた直後の最小未出現値を費用に足す。全要素を消す。 最小費用と、MEXを厳密に下げるために全て消す種類の順序を返す。

## API

`mex_removal_cost_path(values)`。非負32ビット値100万件以下。返す各種類を全消去したあとの残余は無料で処理できる。

~~~cpp
#include "daily/algorithm/MexRemovalCostPath.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{0,0,1}; auto z=mex_removal_cost_path(a); assert(z.cost==2 && z.exhausted.back()==0);
}
~~~

## 正当性と計算量

現在のMEXが $x$ のとき、次に先に品切れする種類を $j<x$ と決める。他種の削除はその後に遅らせても高くならない。従って $d(x)=\min_{j<x}((f_j-1)x+j+d(j))$。$d(0)=0$ から、小さい $j$ の直線をLi Chao木へ加えて各 $x$ の最小費用と前駆を得る。

初期MEXを $M$ として時間 $O(N+M\log(M+1))$、空間 $O(N)$。
