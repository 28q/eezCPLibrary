---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: fast/dp/RangeLIS.hpp
    title: "\u9759\u7684\u306A\u533A\u9593 LIS / LNDS \u9577\u306E\u30AA\u30F3\u30E9\
      \u30A4\u30F3\u554F\u3044\u5408\u308F\u305B"
  - icon: ':warning:'
    path: tests/range_lis.cpp
    title: tests/range_lis.cpp
  - icon: ':warning:'
    path: tests/subunit_monge_product.cpp
    title: tests/subunit_monge_product.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-static-range-lis-query.test.cpp
    title: verify/verify-yosupo-ds/yosupo-static-range-lis-query.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/dp/SubunitMongeProduct.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/dp/SubunitMongeProduct.hpp
  bundledCode: "#line 2 \"fast/dp/SubunitMongeProduct.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/SubunitMongeProduct.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::fast {\nnamespace subunit_monge_detail\
    \ {\nusing V = std::vector<int>;\n\n// For permutations split the inner coordinate,\
    \ recurse, then trace the\n// frontier where the two minimization ranges exchange\
    \ dominance.\ninline V product(const V& p, const V& q) {\n    const int n = int(p.size());\n\
    \    if (n <= 1) return p;\n    if (n <= 16) {\n        // A reduced word for\
    \ q by sorting its inverse permutation.\n        // Multiplication by an adjacent\
    \ transposition exchanges its two\n        // labels only if this adds an inversion\
    \ to the running permutation.\n        std::array<int,16> a{}, b{};\n        std::array<int,120>\
    \ swaps{};\n        int count = 0;\n        for (int i = 0; i < n; ++i) {\n  \
    \          a[p[i]] = i;\n            b[q[i]] = i;\n        }\n        for (int\
    \ i = 1; i < n; ++i)\n            for (int j = i; j > 0 && b[j] < b[j-1]; --j)\
    \ {\n                std::swap(b[j],b[j-1]);\n                swaps[count++] =\
    \ j;\n            }\n        while (count) {\n            const int j = swaps[--count];\n\
    \            if (a[j-1] < a[j]) std::swap(a[j-1],a[j]);\n        }\n        V\
    \ answer(n);\n        for (int i = 0; i < n; ++i) answer[a[i]] = i;\n        return\
    \ answer;\n    }\n    const int m = n/2;\n    V pl(m), pr(n-m), ql(m), qr(n-m),\
    \ cols(n), inverse(n), result(n);\n    int l = 0, r = 0;\n    for (int x : p)\
    \ {\n        if (x < m) pl[l++] = x;\n        else pr[r++] = x-m;\n    }\n   \
    \ for (int i = 0; i < n; ++i) inverse[q[i]] = i;\n    l = r = 0;\n    for (int\
    \ j = 0; j < n; ++j) {\n        const int i = inverse[j];\n        if (i < m)\
    \ {\n            ql[i] = l;\n            cols[l++] = j;\n        } else {\n  \
    \          qr[i-m] = r;\n            cols[m+r++] = j;\n        }\n    }\n    const\
    \ auto a = product(pl,ql), b = product(pr,qr);\n    l = r = 0;\n    for (int i\
    \ = 0; i < n; ++i) {\n        const int col = p[i] < m ? cols[a[l++]] : cols[m+b[r++]];\n\
    \        result[i] = col;\n        inverse[col] = i;\n    }\n    // diff = #right\
    \ points (row < i, col < z)\n    //      - #left  points (row >= i, col >= z).\n\
    \    // It is monotone in both coordinates. Find the first z with diff >= 0.\n\
    \    int z = n, diff = 0;\n    for (int i = 0; i < n; ++i) {\n        while (z\
    \ > 0) {\n            const int u = inverse[z-1];\n            const int loss\
    \ = (u < i) == (p[u] >= m);\n            if (diff < loss) break;\n           \
    \ diff -= loss;\n            --z;\n        }\n        const int j = result[i];\n\
    \        if (p[i] < m) {\n            result[i] = std::min(j,z-1);\n         \
    \   diff += j >= z;\n        } else {\n            result[i] = std::max(j,z-1);\n\
    \            diff += j < z;\n        }\n    }\n    return result;\n}\n} // namespace\
    \ subunit_monge_detail\n\n// The density vector p represents M(i,j) = #{r >= i\
    \ : 0 <= p[r] < j}.\n// Return the density of the min-plus product of M_p and\
    \ M_q. Unmatched\n// rows are -1; columns is the number of columns of the density\
    \ of q.\ninline std::vector<int> subunit_monge_product(const std::vector<int>&\
    \ p,\n                                              const std::vector<int>& q,\
    \ int columns) {\n    using V = std::vector<int>;\n    if (columns < 0) throw\
    \ std::invalid_argument(\"negative column count\");\n    const auto limit = std::size_t(std::numeric_limits<int>::max());\n\
    \    if (p.size() > limit || q.size() > limit) throw std::length_error(\"density\
    \ too large\");\n    const int n = int(p.size()), m = int(q.size());\n    V rows(m,-1),\
    \ col_owner(columns,-1);\n    for (int i = 0; i < n; ++i) {\n        const int\
    \ j = p[i];\n        if (j == -1) continue;\n        if (j < 0 || j >= m || rows[j]\
    \ >= 0) throw std::invalid_argument(\"invalid left density\");\n        rows[j]\
    \ = i;\n    }\n    for (int i = 0; i < m; ++i) {\n        const int j = q[i];\n\
    \        if (j == -1) continue;\n        if (j < 0 || j >= columns || col_owner[j]\
    \ >= 0)\n            throw std::invalid_argument(\"invalid right density\");\n\
    \        col_owner[j] = i;\n    }\n    // Drop empty outer rows/columns, then\
    \ place dummy left rows first and\n    // dummy right columns last. Neither contributes\
    \ at any real boundary.\n    V a, b(m), cols;\n    a.reserve(m);\n    for (int\
    \ j = 0; j < m; ++j) if (rows[j] < 0) a.push_back(j);\n    int first = int(a.size());\n\
    \    for (int j : p) if (j >= 0) a.push_back(j);\n    for (int j = 0; j < columns;\
    \ ++j) if (col_owner[j] >= 0) {\n        b[col_owner[j]] = int(cols.size());\n\
    \        cols.push_back(j);\n    }\n    int k = int(cols.size());\n    for (int\
    \ i = 0; i < m; ++i) if (q[i] < 0) b[i] = k++;\n    const auto c = subunit_monge_detail::product(a,b);\n\
    \    V result(n,-1);\n    for (int i = 0; i < n; ++i) if (p[i] >= 0) {\n     \
    \   const int j = c[first++];\n        if (j < int(cols.size())) result[i] = cols[j];\n\
    \    }\n    return result;\n}\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/SubunitMongeProduct.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/dp/SubunitMongeProduct.hpp.html\n#include\
    \ <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::fast {\nnamespace subunit_monge_detail\
    \ {\nusing V = std::vector<int>;\n\n// For permutations split the inner coordinate,\
    \ recurse, then trace the\n// frontier where the two minimization ranges exchange\
    \ dominance.\ninline V product(const V& p, const V& q) {\n    const int n = int(p.size());\n\
    \    if (n <= 1) return p;\n    if (n <= 16) {\n        // A reduced word for\
    \ q by sorting its inverse permutation.\n        // Multiplication by an adjacent\
    \ transposition exchanges its two\n        // labels only if this adds an inversion\
    \ to the running permutation.\n        std::array<int,16> a{}, b{};\n        std::array<int,120>\
    \ swaps{};\n        int count = 0;\n        for (int i = 0; i < n; ++i) {\n  \
    \          a[p[i]] = i;\n            b[q[i]] = i;\n        }\n        for (int\
    \ i = 1; i < n; ++i)\n            for (int j = i; j > 0 && b[j] < b[j-1]; --j)\
    \ {\n                std::swap(b[j],b[j-1]);\n                swaps[count++] =\
    \ j;\n            }\n        while (count) {\n            const int j = swaps[--count];\n\
    \            if (a[j-1] < a[j]) std::swap(a[j-1],a[j]);\n        }\n        V\
    \ answer(n);\n        for (int i = 0; i < n; ++i) answer[a[i]] = i;\n        return\
    \ answer;\n    }\n    const int m = n/2;\n    V pl(m), pr(n-m), ql(m), qr(n-m),\
    \ cols(n), inverse(n), result(n);\n    int l = 0, r = 0;\n    for (int x : p)\
    \ {\n        if (x < m) pl[l++] = x;\n        else pr[r++] = x-m;\n    }\n   \
    \ for (int i = 0; i < n; ++i) inverse[q[i]] = i;\n    l = r = 0;\n    for (int\
    \ j = 0; j < n; ++j) {\n        const int i = inverse[j];\n        if (i < m)\
    \ {\n            ql[i] = l;\n            cols[l++] = j;\n        } else {\n  \
    \          qr[i-m] = r;\n            cols[m+r++] = j;\n        }\n    }\n    const\
    \ auto a = product(pl,ql), b = product(pr,qr);\n    l = r = 0;\n    for (int i\
    \ = 0; i < n; ++i) {\n        const int col = p[i] < m ? cols[a[l++]] : cols[m+b[r++]];\n\
    \        result[i] = col;\n        inverse[col] = i;\n    }\n    // diff = #right\
    \ points (row < i, col < z)\n    //      - #left  points (row >= i, col >= z).\n\
    \    // It is monotone in both coordinates. Find the first z with diff >= 0.\n\
    \    int z = n, diff = 0;\n    for (int i = 0; i < n; ++i) {\n        while (z\
    \ > 0) {\n            const int u = inverse[z-1];\n            const int loss\
    \ = (u < i) == (p[u] >= m);\n            if (diff < loss) break;\n           \
    \ diff -= loss;\n            --z;\n        }\n        const int j = result[i];\n\
    \        if (p[i] < m) {\n            result[i] = std::min(j,z-1);\n         \
    \   diff += j >= z;\n        } else {\n            result[i] = std::max(j,z-1);\n\
    \            diff += j < z;\n        }\n    }\n    return result;\n}\n} // namespace\
    \ subunit_monge_detail\n\n// The density vector p represents M(i,j) = #{r >= i\
    \ : 0 <= p[r] < j}.\n// Return the density of the min-plus product of M_p and\
    \ M_q. Unmatched\n// rows are -1; columns is the number of columns of the density\
    \ of q.\ninline std::vector<int> subunit_monge_product(const std::vector<int>&\
    \ p,\n                                              const std::vector<int>& q,\
    \ int columns) {\n    using V = std::vector<int>;\n    if (columns < 0) throw\
    \ std::invalid_argument(\"negative column count\");\n    const auto limit = std::size_t(std::numeric_limits<int>::max());\n\
    \    if (p.size() > limit || q.size() > limit) throw std::length_error(\"density\
    \ too large\");\n    const int n = int(p.size()), m = int(q.size());\n    V rows(m,-1),\
    \ col_owner(columns,-1);\n    for (int i = 0; i < n; ++i) {\n        const int\
    \ j = p[i];\n        if (j == -1) continue;\n        if (j < 0 || j >= m || rows[j]\
    \ >= 0) throw std::invalid_argument(\"invalid left density\");\n        rows[j]\
    \ = i;\n    }\n    for (int i = 0; i < m; ++i) {\n        const int j = q[i];\n\
    \        if (j == -1) continue;\n        if (j < 0 || j >= columns || col_owner[j]\
    \ >= 0)\n            throw std::invalid_argument(\"invalid right density\");\n\
    \        col_owner[j] = i;\n    }\n    // Drop empty outer rows/columns, then\
    \ place dummy left rows first and\n    // dummy right columns last. Neither contributes\
    \ at any real boundary.\n    V a, b(m), cols;\n    a.reserve(m);\n    for (int\
    \ j = 0; j < m; ++j) if (rows[j] < 0) a.push_back(j);\n    int first = int(a.size());\n\
    \    for (int j : p) if (j >= 0) a.push_back(j);\n    for (int j = 0; j < columns;\
    \ ++j) if (col_owner[j] >= 0) {\n        b[col_owner[j]] = int(cols.size());\n\
    \        cols.push_back(j);\n    }\n    int k = int(cols.size());\n    for (int\
    \ i = 0; i < m; ++i) if (q[i] < 0) b[i] = k++;\n    const auto c = subunit_monge_detail::product(a,b);\n\
    \    V result(n,-1);\n    for (int i = 0; i < n; ++i) if (p[i] >= 0) {\n     \
    \   const int j = c[first++];\n        if (j < int(cols.size())) result[i] = cols[j];\n\
    \    }\n    return result;\n}\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/dp/SubunitMongeProduct.hpp
  requiredBy:
  - fast/dp/RangeLIS.hpp
  - tests/range_lis.cpp
  - tests/subunit_monge_product.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-static-range-lis-query.test.cpp
documentation_of: fast/dp/SubunitMongeProduct.hpp
layout: document
title: "Subunit Monge \u884C\u5217\u306E min-plus \u7A4D\uFF08\u90E8\u5206\u7F6E\u63DB\
  \u8868\u73FE\uFF09"
---

行と列に高々 1 点ずつある密度を、部分置換として持つ Monge 行列の min-plus 積です。
密な行列を展開せず、密度ベクトルのまま合成できます。

## API

ヘッダー: `fast/dp/SubunitMongeProduct.hpp`。名前空間: `eez::fast`。

`subunit_monge_product(p, q, columns) -> std::vector<int>`

- `p` は n 行の密度、`q` は m 行の密度で、`m = q.size()` です。
  `p[r]` は列 ID `[0,m)`、`q[r]` は列 ID `[0,columns)` を取ります。
  `-1` はその行に点がないことを表します。各ベクトルの非負 ID は重複できません。
- 密度 p が表す行列は `M_p(i,j) = #{r >= i : 0 <= p[r] < j}` です。
  行・列は切断位置なので、`M_p` は `(n+1) × (m+1)`、
  `M_q` は `(m+1) × (columns+1)` です。
- 結果は長さ n の密度です。結果が表す行列は
  `C(i,j) = min_{0 <= t <= m}(M_p(i,t) + M_q(t,j))` です。
  こちらも非負列 ID が重複せず、点のない行は `-1` です。

空のベクトルや `columns=0` も扱えます。
範囲外の値、重複した列 ID、負の列数は `std::invalid_argument`、
内部の int 添字に収まらない長さは `std::length_error` です。
一般の Monge 行列や任意の min-plus 積ではなく、この密度を持つ行列専用です。

## 使用例

```cpp
#include "fast/dp/SubunitMongeProduct.hpp"
#include <cassert>

int main() {
    using eez::fast::subunit_monge_product;
    const std::vector<int> swap = {1, 0};
    // 通常の置換合成と違い、同じ隣接交換をもう一度掛けても変わらない。
    assert(subunit_monge_product(swap, swap, 2) == swap);

    const std::vector<int> partial = {1, -1, 0};
    const std::vector<int> identity = {0, 1};
    assert(subunit_monge_product(partial, identity, 2) == partial);
}
```

## 仕組みと計算量

まず、対応する点がない外側の行と列を一時的に除きます。
不足する左側の行を**実際の行より前**に、右側の列を**実際の列より後**に補うと、
内側の大きさ m の置換 2 個に帰着します。
元の行列を読む切断位置では、補った行は `r >= i` の数え上げに入らず、
補った列は `p[r] < j` の数え上げに入りません。
置換の積を求めた後、元の行と列へ戻します。

置換の積では、内側の座標を半分に分け、再帰で左右の積 A、B を求めます。
出力の列の切断位置 z に対する候補は
`F_left = A(i,z) + #右の点で col < z` と
`F_right = #左の点で row >= i + B(i,z)` です。
差は次の形になり、i と z のどちらを増やしても減りません。

`D = F_left - F_right = #(右の点で row < i, col < z) - #(左の点で row >= i, col >= z)`

各行 i で最初に `D >= 0` になる z を `z0` とし、
その行の再帰結果の点の列を j とします。
左の点の行から次の行へ進むと右候補は常に 1 減り、左候補は `j < z` の場合だけ 1 減ります。
よって積の密度列は `min(j,z0−1)` です。
右の点では左候補は変化せず、右候補が `j < z` の場合だけ 1 減るため、
密度列は `max(j,z0−1)` です。同点は右候補の側に含めます。
z0 は行が進むにつれて左にしか動かないため、各併合を線形時間で実行できます。

サイズ 16 以下では、右の置換の逆置換を隣接交換で整列した手順を逆に適用します。
交換するラベルを t、t+1 とすると変化するのは切断列 t+1 だけです。
そこに 1 を加える範囲は `inverse_p[t] < i <= inverse_p[t+1]` なので、
その範囲が空でない場合だけ p の対応するラベルを交換します。

全体で時間 `O(n + columns + m log m)`、
領域 `O(n + m + columns)` です。
背景となる unit-Monge 行列の手法:
Alexander Tiskin, [*Fast Distance Multiplication of Unit-Monge Matrices*](https://doi.org/10.1007/s00453-013-9830-z),
*Algorithmica* 71 (2015)。

## ローカル計測

Linux、GCC C++20 `-O3 -mno-avx -mno-avx2`、3 回の中央値です。
再帰のみの版は、サイズ 16 以下でも分割を続けた同じアルゴリズムです。

| 内側サイズ / 密度 | 小区間に隣接交換を使う版 | 再帰のみ |
| --- | ---: | ---: |
| 20 万 / 穴なし、無作為な置換 | 約 0.103 秒 | 約 0.133 秒 |
| 20 万 / 約 50% が穴 | 約 0.095 秒 | 約 0.119 秒 |
| 50 万 / 穴なし、無作為な置換 | 約 0.321 秒 | 約 0.328 秒 |

入力と環境に依存し、大きいケースでは差がほとんどない場合もあります。
この API と一致するオンラインジャッジは用いず、小さい密な min-plus 積と直接照合しています。
