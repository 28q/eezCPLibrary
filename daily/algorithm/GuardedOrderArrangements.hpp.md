---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/guarded_order_arrangements.cpp
    title: tests/sequence_transforms/guarded_order_arrangements.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GuardedOrderArrangements.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuardedOrderArrangements.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/GuardedOrderArrangements.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/GuardedOrderArrangements.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuardedOrderArrangements.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include <algorithm>\n\
    #include <cstdint>\n#include <limits>\n#include <map>\n#include <numeric>\n#include\
    \ <optional>\n#include <queue>\n\nnamespace eez::daily::arrangement {\ninline\
    \ bool permute_even_sum_triples(std::vector<int> p, std::vector<int> q) {\n  \
    \  if (p.size() != q.size())\n        return false;\n    auto canon = [](std::vector<int>\
    \ &a) {\n        int n = detail::size(a.size());\n        bool mobile = false;\n\
    \        for (int i = 2; i < n; ++i) {\n            int odds = (a[i] & 1) + (a[i\
    \ - 1] & 1) + (a[i - 2] & 1);\n            mobile |= odds == 2;\n        }\n \
    \       if (mobile) {\n            std::vector<int> odd, even;\n            for\
    \ (int x : a)\n                ((x & 1) ? odd : even).push_back(x);\n        \
    \    std::sort(odd.begin(), odd.end());\n            if (even.size() >= 3)\n \
    \               std::sort(even.begin(), even.end());\n            a = std::move(odd);\n\
    \            a.insert(a.end(), even.begin(), even.end());\n        } else {\n\
    \            for (int i = 0; i < n;) {\n                if (a[i] & 1) {\n    \
    \                ++i;\n                    continue;\n                }\n    \
    \            int j = i + 1;\n                while (j < n && !(a[j] & 1))\n  \
    \                  ++j;\n                if (j - i >= 3)\n                   \
    \ std::sort(a.begin() + i, a.begin() + j);\n                i = j;\n         \
    \   }\n        }\n        return mobile;\n    };\n    bool x = canon(p), y = canon(q);\n\
    \    return x == y && p == q;\n}\ninline bool swap_equal_ends(const std::vector<int>\
    \ &p, const std::vector<int> &q) {\n    if (p.size() != q.size())\n        return\
    \ false;\n    int n = detail::size(p.size());\n    if (n % 2 && p[n / 2] != q[n\
    \ / 2])\n        return false;\n    auto pairs = [&](const auto &a) {\n      \
    \  std::vector<Swap> v;\n        for (int i = 0; i < n / 2; ++i)\n           \
    \ v.emplace_back(std::minmax(a[i], a[n - 1 - i]));\n        std::sort(v.begin(),\
    \ v.end());\n        return v;\n    };\n    return pairs(p) == pairs(q);\n}\n\
    inline bool swap_when_gcd_is_minimum(std::vector<int> p, std::vector<int> q) {\n\
    \    auto check = [](const auto &a) {\n        for (int x : a)\n            if\
    \ (x <= 0)\n                throw std::invalid_argument(\"values must be positive\"\
    );\n    };\n    check(p);\n    check(q);\n    if (p.size() != q.size())\n    \
    \    return false;\n    if (p.empty())\n        return true;\n    int m = *std::min_element(p.begin(),\
    \ p.end());\n    for (std::size_t i = 0; i < p.size(); ++i)\n        if (p[i]\
    \ % m && p[i] != q[i])\n            return false;\n    std::sort(p.begin(), p.end());\n\
    \    std::sort(q.begin(), q.end());\n    return p == q;\n}\ninline std::vector<Swap>\
    \ sort_with_prime_lengths(std::vector<int> p) {\n    detail::permutation(p);\n\
    \    int n = static_cast<int>(p.size());\n    std::vector<char> isp(n + 1, true);\n\
    \    std::vector<int> before(n + 1), at(n);\n    std::vector<Swap> ans;\n    for\
    \ (int i = 2; i <= n / i; ++i)\n        if (isp[i])\n            for (int j =\
    \ i * i; j <= n; j += i)\n                isp[j] = false;\n    for (int i = 2;\
    \ i <= n; ++i)\n        before[i] = isp[i] ? i : before[i - 1];\n    for (int\
    \ i = 0; i < n; ++i)\n        at[p[i]] = i;\n    for (int i = 0; i < n; ++i)\n\
    \        while (at[i] > i) {\n            int j = at[i], k = j - before[j - i\
    \ + 1] + 1;\n            std::swap(at[p[k]], at[p[j]]);\n            std::swap(p[k],\
    \ p[j]);\n            ans.emplace_back(k, j);\n        }\n    return ans;\n}\n\
    inline std::optional<std::vector<int>> flip_into_two_permutations(const std::vector<int>\
    \ &a,\n                                                                  const\
    \ std::vector<int> &b) {\n    if (a.size() != b.size())\n        return {};\n\
    \    int n = detail::size(a.size());\n    std::map<int, std::vector<Swap>> occ;\n\
    \    for (int i = 0; i < n; ++i) {\n        occ[a[i]].emplace_back(i, 0);\n  \
    \      occ[b[i]].emplace_back(i, 1);\n    }\n    std::vector<std::vector<Swap>>\
    \ edges(n);\n    for (const auto &[v, o] : occ) {\n        (void)v;\n        if\
    \ (o.size() != 2)\n            return {};\n        auto [x, h] = o[0];\n     \
    \   auto [y, k] = o[1];\n        int need = h ^ k ^ 1;\n        edges[x].emplace_back(y,\
    \ need);\n        edges[y].emplace_back(x, need);\n    }\n    std::vector<int>\
    \ bit(n, -1), ans;\n    for (int i = 0; i < n; ++i)\n        if (bit[i] < 0) {\n\
    \            std::vector<int> group[2], todo{i};\n            bit[i] = 0;\n  \
    \          while (!todo.empty()) {\n                int u = todo.back();\n   \
    \             todo.pop_back();\n                group[bit[u]].push_back(u);\n\
    \                for (auto [v, t] : edges[u]) {\n                    if (bit[v]\
    \ < 0) {\n                        bit[v] = bit[u] ^ t;\n                     \
    \   todo.push_back(v);\n                    } else if (bit[v] != (bit[u] ^ t))\n\
    \                        return {};\n                }\n            }\n      \
    \      auto &take = group[group[1].size() <= group[0].size() ? 1 : 0];\n     \
    \       ans.insert(ans.end(), take.begin(), take.end());\n        }\n    return\
    \ ans;\n}\nnamespace detail {\nstruct OrderVacancies {\n    int z = 1, n;\n  \
    \  std::vector<int> count;\n    explicit OrderVacancies(int n_) : n(n_) {\n  \
    \      while (z < n)\n            z *= 2;\n        count.assign(2 * z, 0);\n \
    \       for (int i = 0; i < n; ++i)\n            count[z + i] = 1;\n        for\
    \ (int i = z - 1; i > 0; --i)\n            count[i] = count[i * 2] + count[i *\
    \ 2 + 1];\n    }\n    int kth(int k) const {\n        int u = 1;\n        while\
    \ (u < z) {\n            u *= 2;\n            if (k >= count[u]) {\n         \
    \       k -= count[u];\n                ++u;\n            }\n        }\n     \
    \   return u - z;\n    }\n    int rank(int i) const {\n        int s = 0;\n  \
    \      for (int u = z + i; u > 1; u /= 2)\n            if (u % 2)\n          \
    \      s += count[u - 1];\n        return s;\n    }\n    void erase(int i) {\n\
    \        for (int u = z + i; u; u /= 2)\n            --count[u];\n    }\n};\n\
    } // namespace detail\nstruct InversionSwapChoice {\n    std::int64_t change;\n\
    \    std::uint64_t choices;\n    Swap example;\n};\ninline std::optional<InversionSwapChoice>\
    \ best_inversion_swap(const std::vector<int> &a) {\n    int n = detail::size(a.size());\n\
    \    if (n < 2)\n        return {};\n    std::vector<int> key = a;\n    std::sort(key.begin(),\
    \ key.end());\n    key.erase(std::unique(key.begin(), key.end()), key.end());\n\
    \    std::vector<int> rank(n);\n    for (int i = 0; i < n; ++i)\n        rank[i]\
    \ = int(std::lower_bound(key.begin(), key.end(), a[i]) - key.begin());\n    InversionSwapChoice\
    \ best{std::numeric_limits<std::int64_t>::max(), 0, {-1, -1}};\n    for (int i\
    \ = 0; i + 1 < n; ++i) {\n        std::vector<int> bit(key.size() + 1);\n    \
    \    auto prefix = [&](int x) {\n            int sum = 0;\n            for (;\
    \ x; x -= x & -x)\n                sum += bit[x];\n            return sum;\n \
    \       };\n        for (int j = i + 1; j < n; ++j) {\n            int u = std::min(rank[i],\
    \ rank[j]), v = std::max(rank[i], rank[j]);\n            std::int64_t d = 0;\n\
    \            if (u != v) {\n                d = 1LL + prefix(v) - prefix(u + 1)\
    \ + prefix(v + 1) - prefix(u);\n                if (rank[i] > rank[j])\n     \
    \               d = -d;\n            }\n            if (d < best.change)\n   \
    \             best = {d, 1, {i, j}};\n            else if (d == best.change)\n\
    \                ++best.choices;\n            for (int t = rank[j] + 1; t < (int)bit.size();\
    \ t += t & -t)\n                ++bit[t];\n        }\n    }\n    return best;\n\
    }\ninline std::optional<std::uint64_t> position_cost_avoid_equal(const std::vector<int>\
    \ &a,\n                                                              const std::vector<int>\
    \ &b) {\n    if (a.size() != b.size())\n        return {};\n    int n = detail::size(a.size()),\
    \ m = 0, f = 0, maj = 0;\n    std::uint64_t cost = 0;\n    std::map<int, int>\
    \ count;\n    for (int i = 0; i < n; ++i)\n        if (a[i] == b[i]) {\n     \
    \       cost += i;\n            ++m;\n            int c = ++count[a[i]];\n   \
    \         if (c > f) {\n                f = c;\n                maj = a[i];\n\
    \            }\n        }\n    int excess = 2 * f - m;\n    for (int i = 0; i\
    \ < n && excess > 0; ++i)\n        if (a[i] != b[i] && a[i] != maj && b[i] !=\
    \ maj) {\n            cost += i;\n            --excess;\n        }\n    if (excess\
    \ > 0)\n        return {};\n    return cost;\n}\ninline std::optional<Swap> nearest_by_one_swap(const\
    \ std::vector<int> &a, bool smaller = true) {\n    int n = detail::size(a.size());\n\
    \    auto less = [&](int x, int y) { return smaller ? x < y : x > y; };\n    for\
    \ (int i = n - 2; i >= 0; --i)\n        if (less(a[i + 1], a[i])) {\n        \
    \    int j = n - 1;\n            while (!less(a[j], a[i]))\n                --j;\n\
    \            while (j > i + 1 && a[j - 1] == a[j])\n                --j;\n   \
    \         return Swap{i, j};\n        }\n    return {};\n}\ninline std::vector<int>\
    \ reconstruct_indexed_insertions(const std::vector<int> &value,\n            \
    \                                           const std::vector<int> &at) {\n  \
    \  if (value.size() != at.size())\n        throw std::invalid_argument(\"insertion\
    \ lengths\");\n    int n = detail::size(at.size());\n    detail::OrderVacancies\
    \ f(n);\n    std::vector<int> out(n);\n    for (int t = n - 1; t >= 0; --t) {\n\
    \        if (at[t] < 0 || at[t] > t)\n            throw std::invalid_argument(\"\
    insertion position\");\n        int j = f.kth(at[t]);\n        out[j] = value[t];\n\
    \        f.erase(j);\n    }\n    return out;\n}\ninline std::optional<std::vector<int>>\
    \ queue_from_taller_counts(const std::vector<int> &height,\n                 \
    \                                               const std::vector<int> &before)\
    \ {\n    if (height.size() != before.size())\n        return {};\n    int n =\
    \ detail::size(height.size());\n    std::vector<int> ids(n), out(n);\n    std::iota(ids.begin(),\
    \ ids.end(), 0);\n    std::sort(ids.begin(), ids.end(), [&](int i, int j) {\n\
    \        if (height[i] != height[j])\n            return height[i] < height[j];\n\
    \        if (before[i] != before[j])\n            return before[i] > before[j];\n\
    \        return i < j;\n    });\n    detail::OrderVacancies f(n);\n    for (int\
    \ t = 0; t < n; ++t) {\n        int i = ids[t], k = before[i];\n        if (k\
    \ < 0 || k >= n - t || (t && height[i] == height[ids[t - 1]] && k == before[ids[t\
    \ - 1]]))\n            return {};\n        int j = f.kth(k);\n        out[j] =\
    \ i;\n        f.erase(j);\n    }\n    return out;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: daily/algorithm/GuardedOrderArrangements.hpp
  requiredBy:
  - tests/sequence_transforms/guarded_order_arrangements.cpp
  timestamp: '2026-12-25 02:34:35+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GuardedOrderArrangements.hpp
layout: document
title: "GCD\u30FB\u7D20\u6570\u9577\u30FB\u5076\u5947\u6761\u4EF6\u4ED8\u304D\u4EA4\
  \u63DB\u306B\u3088\u308B\u6574\u5217"
---

名前空間は `eez::daily::arrangement`。添字は0始まり。特記しない列の値は負数・重複も可。

~~~cpp
#include "daily/algorithm/GuardedOrderArrangements.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(permute_even_sum_triples({1,2,3},{3,1,2}));
    assert(position_cost_avoid_equal({2,2,2,1,3},{1,2,2,3,3})==10);
}
~~~

<a id="permute-even-sum-triples"></a>

## 和が偶数の連続3項だけを並べ替える

整数列 P,Q に対し、和が偶数の連続3項を任意順に並べ替える操作で一致するか判定する。

`permute_even_sum_triples(p,q)`：必要十分な到達判定。

奇数2個・偶数1個の窓がなければ奇数は固定。偶数 run は長さ3以上だけ内部順を自由にできる。窓があれば2奇数を並べて偶数を運搬し、奇数を片側へ寄せられる。この偶数を仲介に奇数同士を隣接交換できる。残る偶数は3個以上なら自由、2個なら相対順が固定。両入力で窓の有無・対応する正規形を比較する。[ARC155 C 解説](https://atcoder.jp/contests/arc155/editorial/5649)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="swap-equal-prefix-and-suffix"></a>

## 同長の先頭ブロックと末尾ブロックを交換

長さ K を毎回選び、重ならない先頭・末尾 K 項の順序を保って交換する。2列を一致させられるか求める。

`swap_equal_ends(p,q)`：重複可の到達判定。

鏡位置の対は順序なしの対として保存され、奇数長の中央も固定。各対を外から1枚の向き付きカードと見れば、操作は先頭 $K$ 枚を逆順にして全向きを反転する。先頭長1で向きを変え、長い接頭辞の反転でカードを運べるので任意の並べ替え・向きに到達可能。[CF1365F](https://codeforces.com/problemset/problem/1365/F)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="swap-pair-with-gcd-equal-global-min"></a>

## gcd(A[i],A[j])=min(A) のときに限る交換の到達判定

正整数列の2項の最大公約数が列全体の最小値なら交換できる。目標列への到達可否を求める。

`swap_when_gcd_is_minimum(p,q)`：整列目標に限らない判定。

最小値 $m$ の倍数でない項は動けない。倍数の項は、値 $m$ をもつ要素を仲介すれば任意に入れ替えられる。固定位置と全要素の多重集合の一致が必要十分。[CF1401C](https://codeforces.com/problemset/problem/1401/C)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="sort-with-prime-interval-lengths"></a>

## j−i+1 が素数の添字対の交換による置換整列

置換に対し、j−i+1 が素数の位置 i,j の交換だけで整列する。

`sort_with_prime_lengths(p)`：実行可能な交換列。最短・5N 回以下を約束するAPIではない。

ラベルを小さい順に確定する。距離 $d$ を縮めるとき $d+1$ 以下最大の素数 $p$ を選ぶと、$p-1$ 位置だけ左へ進んで確定済み区間に入らない。ベルトランの仮説より残距離は概ね半分以下で、各ラベルにつき $O(\log N)$ 回で足りる。篩と最大素数の前計算込み時間 $O(N\log N)$、補助空間 $O(N)$（返す交換列は別）。[CF432C](https://codeforces.com/problemset/problem/432/C)の固定操作。

<a id="minimum-column-flips-into-two-permutations"></a>

## 上下を交換して各行に全種類を1つずつ配置

2行のラベル列に対し、列の上下交換で各行を同一集合の置換にする。交換列数を最小化する。

`flip_into_two_permutations(a,b)`：最小個数の列ID。任意の整数ラベルに対応。

どのラベルも全体に2個必要。二つの出現の最終行が異なるという条件は、その列の採否の等値または不等値になる。連結成分を2色塗りし、矛盾がなければ採否を成分ごとに反転できるので小さい側を取る。同じ列の同じ値も処理する。[CF1385G](https://codeforces.com/problemset/problem/1385/G)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="choose-swap-minimizing-inversion-count"></a>

## ちょうど1交換後の転倒数を最小化する

重複可の整数列に対し、相異なる2位置をちょうど1度交換して転倒数を最小化する。

`best_inversion_swap(a)`：転倒数の最小変化量・最適組数・一例。2位置がなければ nullopt。

区間端 $x>y$ を交換すると転倒数は $1+2s+e$ 減る。$s$ は中間の項で厳密に両端の間にある数、$e$ はどちらかの端と等しい中間項数。向きが逆なら同量増加し、同値なら変化しない。左端ごとに右端を進め、中間値の Fenwick 木で集計。等しい値の別位置も別の組に数える。[CF362 C](https://codeforces.com/problemset/problem/362/C) の重複可版。時間 $O(N^2\log N)$、空間 $O(N)$。

<a id="avoid-all-equalities-with-index-price"></a>

## i+j を費用とする交換で全位置を不一致にする最小費用

列 A の位置 i,j を費用 i+j で交換し、すべての位置で A と禁止列 B が異なる最小費用を求める。

`position_cost_avoid_equal(a,b)`：最小費用。存在しない場合は nullopt。

一致位置は必ず一度動かす。各ラベルの頻度が一致数の半分以下なら異種を対にでき、奇数個の余りは費用0の添字を仲介して総額を維持する。過半数値 $v$ のある場合、他の一致位置をすべて使っても残る $2f-M$ 個に対し、$A_i,B_i$ ともに $v$ でない一致済みでない位置が必要。添字が小さい順に補えば下界を達成する。[LC2499](https://leetcode.com/problems/minimum-total-cost-to-make-arrays-unequal/)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="nearest-permutation-with-one-swap"></a>

## ちょうど1交換で得られる直前・直後の列

重複可の列に対し、1交換で厳密に小さくなる最大の列、または厳密に大きくなる最小の列を求める。

`nearest_by_one_swap(a,smaller=true)`：最適な交換位置。元列と等しい結果は含めない。

減少させる場合、右から最初の下降位置が最優先で維持できる接頭辞を決める。そこより右は非減少なので、元値未満で最大の値を選ぶ。同値が複数なら最左出現と交換し、大きな値をできるだけ左に残す。増加方向は不等号を反転。[LC1053](https://leetcode.com/problems/previous-permutation-with-one-swap/)。時間 $O(N)$、追加空間 $O(1)$。

<a id="reconstruct-timeline-indexed-insertions"></a>

## 時系列で指定される位置挿入をまとめて復元

空列から時刻 t ごとに値を現在の at[t] 番に挿した最終列を求める。

`reconstruct_indexed_insertions(value,at)`：重複可能な完成列。不正な挿入位置は例外。

逆時間では未確定位置が当時の列に対応し、当時の添字は空き位置中の順位である。高い時刻から順位木で空きを消せば、各要素の最終位置を一度だけ決められる。[LC1389](https://leetcode.com/problems/create-target-array-in-the-given-order/)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="reconstruct-queue-by-taller-predecessors"></a>

## 各要素以上の先行要素数から順序を復元

各要素の値と、自身の値以上の先行要素数が与えられる。全条件を満たす並べ替えを求める。

`queue_from_taller_counts(height,before)`：IDを並べた適合順序。矛盾すれば nullopt。

低い人から置けば、未確定位置が自分以上の人の位置になる。同身長内では前方人数が多い人を先に置き、その空きを削除する。これで同身長の既配置者はすべて右におり順位に干渉しない。同じ高さ・人数の重複は実現できない。[LC406](https://leetcode.com/problems/queue-reconstruction-by-height/)。時間 $O(N\log N)$、空間 $O(N)$。
