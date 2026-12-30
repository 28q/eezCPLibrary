---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/final_permutation_families.cpp
    title: tests/sequence_transforms/final_permutation_families.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstructionPuzzles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstructionPuzzles.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationConstructionPuzzles.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstructionPuzzles.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstructionPuzzles.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <bit>\n#include <cstdint>\n#include <iterator>\n#include\
    \ <map>\n#include <numeric>\n#include <optional>\n#include <queue>\n#include <set>\n\
    namespace eez::daily::arrangement {\ninline std::uint32_t stack_sort_preimages(const\
    \ std::vector<int> &q, std::uint32_t mod = 1000000007,\n                     \
    \                     int limit = 320) {\n    detail::permutation(q);\n    int\
    \ n = static_cast<int>(q.size());\n    if (!mod)\n        throw std::invalid_argument(\"\
    mod\");\n    if (n > limit)\n        throw std::length_error(\"stack preimages\"\
    );\n    std::vector<std::vector<std::uint32_t>> d(n + 1, std::vector<std::uint32_t>(n\
    \ + 1));\n    for (int i = 0; i <= n; ++i)\n        d[i][i] = 1 % mod;\n    for\
    \ (int l = n - 1; l >= 0; --l) {\n        int hi = -1;\n        for (int r = l\
    \ + 1; r <= n; ++r) {\n            hi = std::max(hi, q[r - 1]);\n            if\
    \ (q[r - 1] != hi)\n                continue;\n            std::uint64_t sum =\
    \ 0;\n            for (int m = l; m < r; ++m)\n                sum = (sum + std::uint64_t(d[l][m])\
    \ * d[m][r - 1]) % mod;\n            d[l][r] = static_cast<std::uint32_t>(sum);\n\
    \        }\n    }\n    return d[0][n];\n}\ninline std::uint32_t same_bst_insertion_orders(const\
    \ std::vector<int> &p) {\n    detail::permutation(p);\n    const int n = static_cast<int>(p.size());\n\
    \    constexpr std::uint32_t mod = 1000000007;\n    std::map<int, int> t;\n  \
    \  std::vector<int> parent(n, -1), sub(n, 1);\n    std::uint64_t f = 1, prod =\
    \ 1;\n    for (int i = 0; i < n; ++i) {\n        auto it = t.lower_bound(p[i]);\n\
    \        if (it != t.end())\n            parent[i] = it->second;\n        if (it\
    \ != t.begin())\n            parent[i] = std::max(parent[i], std::prev(it)->second);\n\
    \        t.emplace(p[i], i);\n        f = f * (i + 1) % mod;\n    }\n    for (int\
    \ i = n - 1; i >= 0; --i) {\n        prod = prod * sub[i] % mod;\n        if (parent[i]\
    \ >= 0)\n            sub[parent[i]] += sub[i];\n    }\n    for (int k = mod -\
    \ 2; k; k /= 2) {\n        if (k & 1)\n            f = f * prod % mod;\n     \
    \   prod = prod * prod % mod;\n    }\n    return static_cast<std::uint32_t>(f);\n\
    }\n// next[i] = N means none; -1 means unconstrained.\ninline std::optional<std::vector<int>>\
    \ realize_next_greater_positions(const std::vector<int> &next) {\n    int n =\
    \ detail::size(next.size());\n    int z = 1;\n    while (z < n)\n        z *=\
    \ 2;\n    std::vector<std::vector<int>> g(2 * z);\n    std::vector<int> deg(2\
    \ * z);\n    auto edge = [&](int a, int b) {\n        g[a].push_back(b);\n   \
    \     ++deg[b];\n    };\n    for (int i = 1; i < z; ++i) {\n        edge(i, 2\
    \ * i);\n        edge(i, 2 * i + 1);\n    }\n    for (int i = 0; i < n; ++i) {\n\
    \        int j = next[i];\n        if (j == -1)\n            continue;\n     \
    \   if (j <= i || j > n)\n            return {};\n        if (j < n)\n       \
    \     edge(z + j, z + i);\n        for (int l = z + i + 1, r = z + j; l < r; l\
    \ /= 2, r /= 2) {\n            if (l & 1)\n                edge(z + i, l++);\n\
    \            if (r & 1)\n                edge(z + i, --r);\n        }\n    }\n\
    \    std::queue<int> q;\n    for (int i = 1; i < 2 * z; ++i)\n        if (!deg[i])\n\
    \            q.push(i);\n    std::vector<int> p(n);\n    int left = n;\n    while\
    \ (!q.empty()) {\n        int u = q.front();\n        q.pop();\n        if (u\
    \ >= z && u < z + n)\n            p[u - z] = --left;\n        for (int v : g[u])\n\
    \            if (!--deg[v])\n                q.push(v);\n    }\n    if (left)\n\
    \        return {};\n    return p;\n}\nenum class DistancedStatus { found, impossible,\
    \ limit };\nstruct DistancedSequence {\n    DistancedStatus status;\n    std::vector<int>\
    \ values;\n    std::uint64_t visits;\n};\ninline DistancedSequence greatest_distanced_sequence(int\
    \ n, std::uint64_t budget = 10000000) {\n    if (n < 1 || n > 20)\n        throw\
    \ std::invalid_argument(\"distanced sequence requires 1..20\");\n    std::vector<int>\
    \ a(2 * n - 1);\n    std::uint64_t visits = 0;\n    auto dfs = [&](auto &&self,\
    \ int i, unsigned used) -> DistancedStatus {\n        while (i < (int)a.size()\
    \ && a[i])\n            ++i;\n        if (i == (int)a.size())\n            return\
    \ DistancedStatus::found;\n        if (visits >= budget)\n            return DistancedStatus::limit;\n\
    \        ++visits;\n        for (int k = n; k >= 1; --k)\n            if (!(used\
    \ & (1U << k)) && (k == 1 || (i + k < (int)a.size() && !a[i + k]))) {\n      \
    \          a[i] = k;\n                if (k > 1)\n                    a[i + k]\
    \ = k;\n                auto r = self(self, i + 1, used | (1U << k));\n      \
    \          if (r == DistancedStatus::found)\n                    return r;\n \
    \               a[i] = 0;\n                if (k > 1)\n                    a[i\
    \ + k] = 0;\n                if (r == DistancedStatus::limit)\n              \
    \      return r;\n            }\n        return DistancedStatus::impossible;\n\
    \    };\n    auto r = dfs(dfs, 0, 0);\n    if (r != DistancedStatus::found)\n\
    \        a.clear();\n    return {r, std::move(a), visits};\n}\ninline std::uint64_t\
    \ count_divisible_position_permutations(int n) {\n    if (n < 0 || n > 20)\n \
    \       throw std::invalid_argument(\"divisibility arrangement requires 0..20\"\
    );\n    unsigned end = 1U << n;\n    std::vector<std::uint64_t> dp(end);\n   \
    \ dp[0] = 1;\n    std::vector<unsigned> mask(n + 1);\n    for (int i = 1; i <=\
    \ n; ++i)\n        for (int j = 1; j <= n; ++j)\n            if (!(i % j) || !(j\
    \ % i))\n                mask[i] |= 1U << (j - 1);\n    for (unsigned set = 0;\
    \ set + 1 < end; ++set)\n        for (unsigned avail = mask[1 + std::popcount(set)]\
    \ & ~set; avail; avail &= avail - 1)\n            dp[set | (avail & -avail)] +=\
    \ dp[set];\n    return dp.back();\n}\ninline std::optional<std::vector<int>> permutation_with_k_neighbor_distances(int\
    \ n, int k) {\n    if (n < 0 || n > 100000000 || k < 0)\n        throw std::invalid_argument(\"\
    n/k\");\n    if (n <= 1) {\n        if (k)\n            return {};\n        return\
    \ n ? std::vector<int>{0} : std::vector<int>{};\n    }\n    if (!k || k >= n)\n\
    \        return {};\n    std::vector<int> out;\n    out.reserve(n);\n    for (int\
    \ x = 0; x < n - k - 1; ++x)\n        out.push_back(x);\n    int lo = n - k -\
    \ 1, hi = n - 1;\n    while (lo <= hi) {\n        out.push_back(lo++);\n     \
    \   if (lo <= hi)\n            out.push_back(hi--);\n    }\n    return out;\n\
    }\nstruct CompletedChordMatching {\n    std::vector<Swap> added;\n    std::int64_t\
    \ crossings;\n};\ninline CompletedChordMatching maximize_completed_chord_crossings(int\
    \ pairs, const std::vector<Swap> &fixed) {\n    if (pairs < 0 || pairs > 50000000)\n\
    \        throw std::invalid_argument(\"chord count\");\n    int n = 2 * pairs;\n\
    \    std::vector<int> mate(n, -1);\n    auto put = [&](int i, int j) {\n     \
    \   if (i < 0 || i >= n || j < 0 || j >= n || i == j || mate[i] >= 0 || mate[j]\
    \ >= 0)\n            throw std::invalid_argument(\"chord endpoint\");\n      \
    \  mate[i] = j;\n        mate[j] = i;\n    };\n    for (auto [i, j] : fixed)\n\
    \        put(i, j);\n    std::vector<int> free;\n    for (int i = 0; i < n; ++i)\n\
    \        if (mate[i] < 0)\n            free.push_back(i);\n    CompletedChordMatching\
    \ res;\n    res.crossings = 0;\n    int m = static_cast<int>(free.size() / 2);\n\
    \    for (int i = 0; i < m; ++i) {\n        put(free[i], free[i + m]);\n     \
    \   res.added.emplace_back(free[i], free[i + m]);\n    }\n    std::vector<int>\
    \ bit(n + 1);\n    auto sum = [&](int x) {\n        int s = 0;\n        for (;\
    \ x; x -= x & -x)\n            s += bit[x];\n        return s;\n    };\n    for\
    \ (int j = 0; j < n; ++j) {\n        int i = mate[j];\n        if (i < j)\n  \
    \          res.crossings += sum(j) - sum(i + 1);\n        for (int k = std::min(i,\
    \ j) + 1; k <= n; k += k & -k)\n            bit[k] += (i > j ? 1 : -1);\n    }\n\
    \    return res;\n}\nstruct ConsensusOrder {\n    std::vector<int> order;\n  \
    \  std::uint64_t cost;\n};\ninline ConsensusOrder minimum_total_adjacent_consensus(int\
    \ n, const std::vector<std::vector<int>> &ballots) {\n    if (n < 0 || n > 20\
    \ || ballots.size() > 100000000U)\n        throw std::invalid_argument(\"consensus\
    \ sizes\");\n    std::vector<std::vector<int>> before(n, std::vector<int>(n));\n\
    \    for (const auto &b : ballots) {\n        if ((int)b.size() != n)\n      \
    \      throw std::invalid_argument(\"ballot length\");\n        detail::permutation(b);\n\
    \        for (int j = 0; j < n; ++j)\n            for (int i = 0; i < j; ++i)\n\
    \                ++before[b[i]][b[j]];\n    }\n    unsigned end = 1U << n;\n \
    \   std::vector<std::uint64_t> dp(end, ~std::uint64_t{0});\n    std::vector<int>\
    \ last(end, -1);\n    dp[0] = 0;\n    for (unsigned s = 1; s < end; ++s)\n   \
    \     for (unsigned a = s; a; a &= a - 1) {\n            int x = std::countr_zero(a);\n\
    \            unsigned rest = s ^ (1U << x);\n            std::uint64_t cost =\
    \ dp[rest];\n            for (unsigned b = rest; b; b &= b - 1)\n            \
    \    cost += before[x][std::countr_zero(b)];\n            if (cost < dp[s]) {\n\
    \                dp[s] = cost;\n                last[s] = x;\n            }\n\
    \        }\n    std::vector<int> p;\n    for (unsigned s = end - 1; s;) {\n  \
    \      int x = last[s];\n        p.push_back(x);\n        s ^= 1U << x;\n    }\n\
    \    std::reverse(p.begin(), p.end());\n    return {std::move(p), dp.back()};\n\
    }\nstruct TurboStep {\n    int value, original_index, swaps;\n    bool to_left;\n\
    };\nstruct TurboSortPlan {\n    std::vector<TurboStep> steps;\n    std::uint64_t\
    \ total_swaps = 0;\n};\n// Move only the selected minimum/maximum to its end of\
    \ the active interval.\ninline TurboSortPlan alternating_extrema_adjacent_plan(const\
    \ std::vector<int> &p, bool minimum_first = true) {\n    detail::permutation(p);\n\
    \    const int n = static_cast<int>(p.size());\n    std::vector<int> pos(n), live(n\
    \ + 1);\n    for (int i = 0; i < n; ++i) {\n        pos[p[i]] = i;\n        live[i\
    \ + 1] = (i + 1) & -(i + 1);\n    }\n    TurboSortPlan ans;\n    ans.steps.reserve(n);\n\
    \    int lo = 0, hi = n - 1;\n    for (int t = 0; t < n; ++t) {\n        const\
    \ bool left = (t % 2 == 0) == minimum_first;\n        const int x = left ? lo++\
    \ : hi--, at = pos[x];\n        int before = 0;\n        for (int i = at; i; i\
    \ -= i & -i)\n            before += live[i];\n        const int count = left ?\
    \ before : n - t - 1 - before;\n        ans.steps.push_back({x, at, count, left});\n\
    \        ans.total_swaps += static_cast<std::uint64_t>(count);\n        for (int\
    \ i = at + 1; i <= n; i += i & -i)\n            --live[i];\n    }\n    return\
    \ ans;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationConstructionPuzzles.hpp
  requiredBy:
  - tests/sequence_transforms/final_permutation_families.cpp
  timestamp: '2026-12-25 02:41:42+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationConstructionPuzzles.hpp
layout: document
title: "\u9806\u5217\u306E\u9006\u69CB\u6210\u30FB\u5408\u610F\u9806\u4F4D\u30FB\u8DDD\
  \u96E2\u5236\u7D04"
---

名前空間 `eez::daily::arrangement`。問題ごとに使う操作を固定しており、任意操作の探索器ではない。添字は0始まり。

~~~cpp
#include "daily/algorithm/PermutationConstructionPuzzles.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(stack_sort_preimages({0,1,2})==5);
    assert(count_divisible_position_permutations(3)==3);
}
~~~

<a id="count-west-stack-sort-preimages"></a>

## 指定出力を持つ単一スタックの強制整列の元順列数

左から読み、トップが次値より小さい間に必ず取り出してから挿入する。最後にすべて取り出した出力 Q を生む置換を数える。

`stack_sort_preimages(q,mod,limit)`：指定の正32ビット法での総数。任意時刻に取り出せる鉄道スタックとは別。

元順列を最大値 $m$ の左右 $L,R$ で分けると出力は $s(L),s(R),m$。したがって出力区間の最後が最大でない場合は0、そうでなければ左・右の分割点ごとに各逆像数の積を足す。区間に現れるラベルはすべて異なるため、各分割を重複なく数える。時間 $O(N^3)$、空間 $O(N^2)$。既定上限320を超えると `length_error`。空出力の元は空置換1通り。

<a id="count-orders-preserving-insertion-bst"></a>

## 同じ二分探索木を作る挿入順を数える

相異なるラベルを順に通常の二分探索木に挿入する。元と同じラベル付き木を作る全挿入順を数える。

`same_bst_insertion_orders(p)`：元順も含む総数を 1,000,000,007 で割った余り。

新しいキーの親は既挿入の直前・直後キーのうち後から挿された方。逆挿入順で部分木サイズを集計する。左右部分木の挿入順は独立、子孫は親より後なので、二項係数で混ぜる再帰から総数は $N!/\prod_v s_v$（$s_v$ は部分木サイズ）。$N\le10^8$ のため分母は法の倍数でない。[LC1569](https://leetcode.com/problems/number-of-ways-to-reorder-array-to-get-same-bst/) の別の並べ方だけなら答えから1を引く。時間 $O(N\log N)$、空間 $O(N)$。

<a id="realize-partial-next-greater-indices"></a>

## 右側の最初の大きい位置を実現する置換

各位置について、右側で初めて自身より大きくなる位置を一部または全部指定する。条件を満たす置換を構成する。

`realize_next_greater_positions(next)`：1例または nullopt。N は該当なし、−1は指定なし。

指定先 $j$ が実在すれば $P_j>P_i$。間の全位置には $P_i>P_k$ が必要かつ十分。「区間の全てより大きい」を区間木の被覆ノードへの辺にまとめ、木は親から子へ向ける。大小の制約が閉路を持たなければトポロジカル順に葉へ大きいラベルから置ける。[CF1158 C](https://codeforces.com/problemset/problem/1158/C)。時間・空間 $O(N\log N)$。

<a id="greatest-distanced-double-occurrences"></a>

## 各ラベルの2出現をちょうど指定距離に置く

1は1個、2,…,N は2個ずつ置き、値 k の2出現の位置差が k となる辞書順最大列を求める。

`greatest_distanced_sequence(n,budget=10000000)`：最大列または訪問上限。上限を「不可能」としない。

最初の空き位置へ、大きい未使用値から2枠同時（1のみ単独）に置く。任意の解のその位置はこの選択肢のどれかに一意に属するため、最初の完解が辞書順最大。状態数 $S$、時間 $O(NS)$、空間 $O(N)$。$1\le N\le20$、訪問予算に達した時は `limit` を返し、枝を尽くした時だけ `impossible`。[LC1718](https://leetcode.com/problems/construct-the-lexicographically-largest-valid-sequence/)。

<a id="count-divisibility-position-arrangements"></a>

## 各 i で i|P[i] または P[i]|i を満たす順列数

1,…,N の置換のうち、各位置 i の値が i の約数または倍数になるものを数える。

`count_divisible_position_permutations(n)`：N≤20 の範囲で正確な64ビット総数。

使用済みラベル集合 $S$ だけで次の位置 $\lvert S\rvert+1$ が決まる。事前に位置ごとの許可ラベルをビット集合にし、未使用かつ許された各値を追加して数を足す。$20!$ が64ビットに収まるため中間・答えとも正確。[LC526](https://leetcode.com/problems/beautiful-arrangement/)。時間 $O(N2^N)$、空間 $O(2^N)$。

<a id="prescribe-number-of-neighbor-gaps"></a>

## 隣接差の種類数をちょうど K にする置換

0,…,N−1 の置換に対し、隣り合う値の絶対差がちょうど K 種類になる1例を求める。

`permutation_with_k_neighbor_distances(n,k)`：可否とその置換。空列・1項では K=0 のみ。

$N\ge2$ の必要条件は $1\le K<N$。先頭に小さい値を昇順で置き、残り $K+1$ 項は最小・最大を交互に取る。後者で差 $K,K-1,\ldots,1$ が現れ、前との接続も差1なので十分。[LC667](https://leetcode.com/problems/beautiful-arrangement-ii/)。時間・出力込み空間 $O(N)$。

<a id="complete-chords-for-maximum-crossings"></a>

## 円周上の未割当点を組にして交差を最大化

円周上の2N個の端点に既存の互いに素なペアがある。残りをペアにして、円内の交差数を最大化する。

`maximize_completed_chord_crossings(n,fixed)`：新規ペアと最大交差数。端点の重複は例外。

残る $2M$ 点を円周順に並べ、$i$ と $i+M$ を結ぶ。全新規弦は相互に交差する。既存弦の片側に未割当点が $t$ 個なら交差可能数は高々 $\min(t,2M-t)$。少ない側は半周以下の連続位置なので各点の相方は別側にあり、この上限も全既存弦で同時達成。交差数は開いている弦の左端を Fenwick 木で数える。[CF1552 C](https://codeforces.com/problemset/problem/1552/C)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="minimize-total-adjacent-distance-to-rankings"></a>

## 複数順位への隣接交換距離和を最小化

同じラベルの複数の順位表に対し、各表からの最小隣接交換数の和が最小となる1本の順位を作る。

`minimum_total_adjacent_consensus(n,ballots)`：最小距離和と1つの最適合意順位。N≤20。

順位表の各2ラベルの相対順を数える。合意順序と逆になる全対の総数が隣接交換距離和である。部分集合 DP で末尾に $x$ を選べば、先行集合 $S$ への追加費用は各表で $x$ が $S$ のラベルより先だった回数の和。候補の最小を取り、最後の追加ラベルから復元する。票数 $B$、時間 $O(BN^2+N^2 2^N)$、空間 $O(N^2+2^N)$。

<a id="alternate-extrema-to-ends-by-adjacent-swaps"></a>

## 未固定列の最小・最大を交互に両端へ送る

置換 P から、未固定部分の最小値を左端、最大値を右端へ交互に隣接交換で送って固定する。各段階の交換数を求める。

`alternating_extrema_adjacent_plan(p,minimum_first=true)`：各段階の値・元位置・方向・最小交換数と合計。最大から始める指定も可。

未固定の他要素の相対順は変わらない。最小を左へ送るときは残る先行要素すべてとちょうど1回ずつ交換する必要があり、最大を右へ送るときは後続要素について同様。元位置ごとの生存数を Fenwick 木で管理し、順位を数えてからその位置を消す。手順は各段階の隣接交換の向きと回数に圧縮できる。[Kattis Turbo](https://open.kattis.com/problems/turbo) は最小から開始する。時間 $O(N\log N)$、空間 $O(N)$。
