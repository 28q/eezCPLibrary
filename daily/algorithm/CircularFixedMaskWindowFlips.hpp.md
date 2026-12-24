---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_circular_fixed_mask_window_flips.cpp
    title: tests/daily_circular_fixed_mask_window_flips.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CircularFixedMaskWindowFlips.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularFixedMaskWindowFlips.hpp
  bundledCode: "#line 2 \"daily/algorithm/CircularFixedMaskWindowFlips.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularFixedMaskWindowFlips.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <cstdint>\n\
    #include <numeric>\n#include <optional>\n#include <ranges>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace circular_fixed_mask_detail {\n// Fix the start\
    \ at residue r to 0 and follow offsets +k until coming back.\n// Return whether\
    \ the final edge is consistent with the seed.\ntemplate<class Bit, class Visit>\n\
    bool walk(std::size_t n, std::size_t k, std::size_t r, Bit bit, Visit visit) {\n\
    \    bool x = false;\n    auto i = r;\n    do {\n        visit(i, x);\n      \
    \  i = i < n - k ? i + k : i - (n - k); // (i+k)%n without overflow\n        x\
    \ ^= bit(i) != bit(i ? i-1 : n-1);\n    } while (i != r);\n    return !x;\n}\n\
    \ntemplate<bool Witness, class P, class Q, class Emit>\nstd::optional<std::size_t>\
    \ solve(const P& p, const Q& q, std::uint64_t mask,\n                        \
    \         std::size_t k, Emit emit) {\n    using A = std::ranges::range_value_t<P>;\n\
    \    using B = std::ranges::range_value_t<Q>;\n    static_assert(std::integral<A>\
    \ && std::integral<B> && sizeof(A)<=8 && sizeof(B)<=8);\n    const std::size_t\
    \ n = p.size();\n    if (n != q.size()) return std::nullopt;\n    bool changed\
    \ = false;\n    for (std::size_t i = 0; i < n; ++i) {\n        const auto delta\
    \ = std::uint64_t(p[i]) ^ std::uint64_t(q[i]);\n        if (delta != 0 && delta\
    \ != mask) return std::nullopt;\n        changed |= delta != 0;\n    }\n    if\
    \ (!changed) return 0; // covers empty, mask=0, k=0 and k>n (no legal move)\n\
    \    if (!k || k > n) return std::nullopt;\n    const auto bit = [&](std::size_t\
    \ i) { return std::uint64_t(p[i]) != std::uint64_t(q[i]); };\n    const auto g\
    \ = std::gcd(n, k), len = n/g;\n    const bool toggles = (k/g)%2 != 0;\n    bool\
    \ cover = false;\n    std::size_t count = 0, cheapest = 0, penalty = len;\n  \
    \  for (std::size_t r = 0; r < g; ++r) {\n        std::size_t ones = 0;\n    \
    \    if (!walk(n, k, r, bit, [&](std::size_t i, bool x) {\n                ones\
    \ += x;\n                // Exactly the k starts covering position zero.\n   \
    \             if (x && (i == 0 || i > n-k)) cover = !cover;\n            })) return\
    \ std::nullopt;\n        const auto zeros = len - ones;\n        if (toggles &&\
    \ ones > zeros) cover = !cover;\n        const auto lo = std::min(ones, zeros),\
    \ gap = std::max(ones, zeros) - lo;\n        count += lo;\n        if (gap < penalty)\
    \ { penalty = gap; cheapest = r; }\n    }\n    const bool repair = cover != bit(0);\n\
    \    if (repair && !toggles) return std::nullopt;\n    if (repair) count += penalty;\n\
    \    if constexpr (Witness) {\n        for (std::size_t r = 0; r < g; ++r) {\n\
    \            std::size_t ones = 0;\n            walk(n, k, r, bit, [&](std::size_t,\
    \ bool x){ ones += x; });\n            const bool invert = (ones > len - ones)\
    \ != (repair && r == cheapest);\n            walk(n, k, r, bit, [&](std::size_t\
    \ i, bool x){ if (x != invert) emit(i); });\n        }\n    }\n    return count;\n\
    }\n} // namespace circular_fixed_mask_detail\n\n// Each operation XORs the SAME\
    \ mask over k consecutive cyclic cells. A plan is\n// a minimum set of 0-based\
    \ start indices, in unspecified order (moves commute).\ntemplate<class P, class\
    \ Q>\nstd::optional<std::size_t> circular_fixed_mask_window_count(\n        const\
    \ P& p, const Q& q, std::uint64_t mask, std::size_t k) {\n    return circular_fixed_mask_detail::solve<false>(p,\
    \ q, mask, k, [](std::size_t){});\n}\ntemplate<class P, class Q>\nstd::optional<std::vector<std::size_t>>\
    \ circular_fixed_mask_window_plan(\n        const P& p, const Q& q, std::uint64_t\
    \ mask, std::size_t k) {\n    std::vector<std::size_t> starts;\n    if (!circular_fixed_mask_detail::solve<true>(p,\
    \ q, mask, k,\n            [&](std::size_t i){ starts.push_back(i); })) return\
    \ std::nullopt;\n    return starts;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularFixedMaskWindowFlips.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularFixedMaskWindowFlips.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <cstdint>\n\
    #include <numeric>\n#include <optional>\n#include <ranges>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace circular_fixed_mask_detail {\n// Fix the start\
    \ at residue r to 0 and follow offsets +k until coming back.\n// Return whether\
    \ the final edge is consistent with the seed.\ntemplate<class Bit, class Visit>\n\
    bool walk(std::size_t n, std::size_t k, std::size_t r, Bit bit, Visit visit) {\n\
    \    bool x = false;\n    auto i = r;\n    do {\n        visit(i, x);\n      \
    \  i = i < n - k ? i + k : i - (n - k); // (i+k)%n without overflow\n        x\
    \ ^= bit(i) != bit(i ? i-1 : n-1);\n    } while (i != r);\n    return !x;\n}\n\
    \ntemplate<bool Witness, class P, class Q, class Emit>\nstd::optional<std::size_t>\
    \ solve(const P& p, const Q& q, std::uint64_t mask,\n                        \
    \         std::size_t k, Emit emit) {\n    using A = std::ranges::range_value_t<P>;\n\
    \    using B = std::ranges::range_value_t<Q>;\n    static_assert(std::integral<A>\
    \ && std::integral<B> && sizeof(A)<=8 && sizeof(B)<=8);\n    const std::size_t\
    \ n = p.size();\n    if (n != q.size()) return std::nullopt;\n    bool changed\
    \ = false;\n    for (std::size_t i = 0; i < n; ++i) {\n        const auto delta\
    \ = std::uint64_t(p[i]) ^ std::uint64_t(q[i]);\n        if (delta != 0 && delta\
    \ != mask) return std::nullopt;\n        changed |= delta != 0;\n    }\n    if\
    \ (!changed) return 0; // covers empty, mask=0, k=0 and k>n (no legal move)\n\
    \    if (!k || k > n) return std::nullopt;\n    const auto bit = [&](std::size_t\
    \ i) { return std::uint64_t(p[i]) != std::uint64_t(q[i]); };\n    const auto g\
    \ = std::gcd(n, k), len = n/g;\n    const bool toggles = (k/g)%2 != 0;\n    bool\
    \ cover = false;\n    std::size_t count = 0, cheapest = 0, penalty = len;\n  \
    \  for (std::size_t r = 0; r < g; ++r) {\n        std::size_t ones = 0;\n    \
    \    if (!walk(n, k, r, bit, [&](std::size_t i, bool x) {\n                ones\
    \ += x;\n                // Exactly the k starts covering position zero.\n   \
    \             if (x && (i == 0 || i > n-k)) cover = !cover;\n            })) return\
    \ std::nullopt;\n        const auto zeros = len - ones;\n        if (toggles &&\
    \ ones > zeros) cover = !cover;\n        const auto lo = std::min(ones, zeros),\
    \ gap = std::max(ones, zeros) - lo;\n        count += lo;\n        if (gap < penalty)\
    \ { penalty = gap; cheapest = r; }\n    }\n    const bool repair = cover != bit(0);\n\
    \    if (repair && !toggles) return std::nullopt;\n    if (repair) count += penalty;\n\
    \    if constexpr (Witness) {\n        for (std::size_t r = 0; r < g; ++r) {\n\
    \            std::size_t ones = 0;\n            walk(n, k, r, bit, [&](std::size_t,\
    \ bool x){ ones += x; });\n            const bool invert = (ones > len - ones)\
    \ != (repair && r == cheapest);\n            walk(n, k, r, bit, [&](std::size_t\
    \ i, bool x){ if (x != invert) emit(i); });\n        }\n    }\n    return count;\n\
    }\n} // namespace circular_fixed_mask_detail\n\n// Each operation XORs the SAME\
    \ mask over k consecutive cyclic cells. A plan is\n// a minimum set of 0-based\
    \ start indices, in unspecified order (moves commute).\ntemplate<class P, class\
    \ Q>\nstd::optional<std::size_t> circular_fixed_mask_window_count(\n        const\
    \ P& p, const Q& q, std::uint64_t mask, std::size_t k) {\n    return circular_fixed_mask_detail::solve<false>(p,\
    \ q, mask, k, [](std::size_t){});\n}\ntemplate<class P, class Q>\nstd::optional<std::vector<std::size_t>>\
    \ circular_fixed_mask_window_plan(\n        const P& p, const Q& q, std::uint64_t\
    \ mask, std::size_t k) {\n    std::vector<std::size_t> starts;\n    if (!circular_fixed_mask_detail::solve<true>(p,\
    \ q, mask, k,\n            [&](std::size_t i){ starts.push_back(i); })) return\
    \ std::nullopt;\n    return starts;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CircularFixedMaskWindowFlips.hpp
  requiredBy:
  - tests/daily_circular_fixed_mask_window_flips.cpp
  timestamp: '2026-12-24 01:17:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CircularFixedMaskWindowFlips.hpp
layout: document
title: "\u5186\u74B0\u306E\u56FA\u5B9A\u9577\u533A\u9593\u3092\u540C\u3058\u30DE\u30B9\
  \u30AF\u3067 XOR \u3059\u308B\u6700\u5C0F\u56DE\u6570"
---

## 問題

長さ $N$ の整数列 $P,Q$、マスク $h$、長さ $k$ が与えられる。1 手で開始位置 $i$ を選び、円環上の $k$ 個 $i,i+1,\ldots,i+k-1$ のすべてに同じ $h$ を XOR する（添字は $N$ を法とする）。$P$ を $Q$ にできるかと、可能なら**最小手数**およびその開始位置列を求める。

たとえば $[0,0,0,0,0]\to[7,7,0,0,7]$ は $k=3,h=7$ のとき 1 手。位置 4 から始めて、右端をまたいで位置 0,1 まで変更する。

## 使用例

~~~cpp
#include "daily/algorithm/CircularFixedMaskWindowFlips.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace eez::daily;
    std::vector<int> p(5), q{7,7,0,0,7};
    auto h = circular_fixed_mask_window_plan(p,q,7,3);
    assert(h && h->size()==1 && h->front()==4);
    for (auto s : *h)
        for (unsigned d=0; d<3; ++d) p[(s+d)%p.size()] ^= 7;
    assert(p==q);
}
~~~

## API と計算量

| API (`eez::daily`) | 結果 |
|---|---|
| `circular_fixed_mask_window_count(p,q,h,k)` | 最小手数 (`optional<size_t>`) |
| `circular_fixed_mask_window_plan(p,q,h,k)` | 最短手順の開始添字を 0 始まりで返す。各位置は最大 1 回。順序は任意 |

両 API は $O(N)$ 時間。回数の補助領域は $O(1)$、手順は出力 $S$ 個の保存に $O(S)$。解の個数や操作順の通り数は数えない。端をまたげない問題には [直線上の固定マスク区間 XOR](../algorithm/FixedMaskIntervalXor.hpp.html) を使う。

列の長さが違う場合、または到達不能なら `nullopt`。要素は 64 bit 以内の整数で、双方を `uint64_t` に変換して比較する。各要素の差分 XOR は 0 か $h$ に限られる。$k=0$・$k>N$（許可区間なし）・$h=0$ では一致しているときだけ 0 手。空列同士も 0 手。$k=N>0$ では全体を 1 回反転するか、何もしないかの二択となる。

## 判定と最小化

$P_i\ne Q_i$ を $b_i=1$、変更不要を $b_i=0$ とする。同じ開始点を 2 回選ぶと打ち消し合うので、開始点 $i$ を使うかをビット $x_i$ で表せばよい。位置 $i$ の被覆パリティはそこを覆う $k$ 開始点の XOR。それがすべての $i$ で $b_i$ と一致するのが必要十分である。

隣り合う被覆の式を XOR すると、中間の $k-1$ 個が消えて

$$
x_i\mathbin\oplus x_{i-k}=b_i\mathbin\oplus b_{i-1}.
$$

$g=\gcd(N,k)$ とおく。添字を $k$ ずつ進めると $g$ 個の独立な閉路になる。各閉路で最初の $x$ を 0 に固定すれば残りは一意。1 周して値が合わないなら不可能。合えば、この候補と**閉路全体を反転した候補**だけが残る。

隣接差はもう一致しているので、最後に位置 0 の被覆だけを合わせれば全位置で一致する。位置 0 を覆う連続した $k$ 開始点には、各閉路の要素がちょうど $k/g$ 個含まれる。まず閉路ごとに 1 の少ない側を選ぶ。これで位置 0 が合えば最小。合わず、$k/g$ が偶数なら閉路を反転しても変わらず不可能。奇数なら反転する閉路数を奇数にすればよく、手数の増分が最小の閉路を一つだけ反転すれば最適となる。

## 検証

短い円環では各開始点を実際に反転する BFS の最短距離と全目標を照合し、返された開始点を再生する。大きいケースでは奇数・偶数長、全周、端越え、および閉路数が多い場合を別実装で検証する。
