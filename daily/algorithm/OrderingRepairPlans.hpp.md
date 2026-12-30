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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderingRepairPlans.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderingRepairPlans.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OrderingRepairPlans.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderingRepairPlans.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderingRepairPlans.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include <algorithm>\n\
    #include <cstdint>\n#include <deque>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <set>\nnamespace eez::daily::arrangement {\n// Unlocked\
    \ entries may be replaced by arbitrary mathematical integers.\ninline std::optional<int>\
    \ strict_replacements_with_anchors(const std::vector<int> &a,\n              \
    \                                             const std::vector<bool> &fixed)\
    \ {\n    if (a.size() != fixed.size())\n        throw std::invalid_argument(\"\
    fixed flags\");\n    int n = detail::size(a.size());\n    std::int64_t low = std::numeric_limits<std::int64_t>::min();\n\
    \    int begin = 0, edits = 0;\n    for (int i = 0; i <= n; ++i)\n        if (i\
    \ == n || fixed[i]) {\n            auto high = i == n ? std::numeric_limits<std::int64_t>::max()\
    \ : std::int64_t(a[i]) - i;\n            if (high < low)\n                return\
    \ {};\n            std::vector<std::int64_t> tails;\n            for (int j =\
    \ begin; j < i; ++j) {\n                auto x = std::int64_t(a[j]) - j;\n   \
    \             if (x < low || x > high)\n                    continue;\n      \
    \          auto it = std::upper_bound(tails.begin(), tails.end(), x);\n      \
    \          if (it == tails.end())\n                    tails.push_back(x);\n \
    \               else\n                    *it = x;\n            }\n          \
    \  edits += (i - begin) - static_cast<int>(tails.size());\n            begin =\
    \ i + 1;\n            low = high;\n        }\n    return edits;\n}\nstruct ReversedDot\
    \ {\n    std::int64_t value;\n    Interval interval;\n};\ninline ReversedDot maximize_dot_after_reversal(const\
    \ std::vector<int> &a, const std::vector<int> &b) {\n    int n = detail::size(a.size());\n\
    \    if (a.size() != b.size())\n        throw std::invalid_argument(\"lengths\"\
    );\n    if (n > 6000)\n        throw std::length_error(\"quadratic cap\");\n \
    \   std::int64_t base = 0;\n    for (int i = 0; i < n; ++i) {\n        if (a[i]\
    \ < -1000000 || a[i] > 1000000 || b[i] < -1000000 || b[i] > 1000000)\n       \
    \     throw std::invalid_argument(\"absolute value cap\");\n        base += std::int64_t(a[i])\
    \ * b[i];\n    }\n    ReversedDot ans{base, {0, 0}};\n    auto grow = [&](int\
    \ l, int r) {\n        auto v = base;\n        for (; l >= 0 && r < n; --l, ++r)\
    \ {\n            v += (std::int64_t(a[r]) - a[l]) * (std::int64_t(b[l]) - b[r]);\n\
    \            if (v > ans.value)\n                ans = {v, {l, r + 1}};\n    \
    \    }\n    };\n    for (int i = 0; i < n; ++i) {\n        grow(i - 1, i + 1);\n\
    \        grow(i, i + 1);\n    }\n    return ans;\n}\ninline std::optional<std::vector<int>>\
    \ one_sided_permutation_slots(const std::vector<int> &a,\n                   \
    \                                                const std::vector<bool> &may_decrease)\
    \ {\n    if (a.size() != may_decrease.size())\n        throw std::invalid_argument(\"\
    direction flags\");\n    int n = detail::size(a.size());\n    std::vector<int>\
    \ p(n), down, up;\n    for (int i = 0; i < n; ++i)\n        (may_decrease[i] ?\
    \ down : up).push_back(i);\n    auto order = [&](int i, int j) { return a[i] !=\
    \ a[j] ? a[i] < a[j] : i < j; };\n    std::sort(down.begin(), down.end(), order);\n\
    \    std::sort(up.begin(), up.end(), order);\n    int t = 0;\n    for (int i :\
    \ down) {\n        p[i] = ++t;\n        if (p[i] > a[i])\n            return {};\n\
    \    }\n    for (int i : up) {\n        p[i] = ++t;\n        if (p[i] < a[i])\n\
    \            return {};\n    }\n    return p;\n}\ninline std::vector<Interval>\
    \ shortest_erasures_for_sorted_remainder(const std::vector<int> &a) {\n    int\
    \ n = detail::size(a.size()), s = n;\n    while (s > 0 && (s == n || a[s - 1]\
    \ <= a[s]))\n        --s;\n    if (!s)\n        return {{0, 0}};\n    int r =\
    \ s, best = n;\n    std::vector<Interval> ans;\n    for (int l = 0; l <= n &&\
    \ (l < 2 || a[l - 2] <= a[l - 1]); ++l) {\n        r = std::max(r, l);\n     \
    \   while (r < n && l > 0 && a[l - 1] > a[r])\n            ++r;\n        if (r\
    \ - l < best) {\n            best = r - l;\n            ans.clear();\n       \
    \ }\n        if (r - l == best)\n            ans.emplace_back(l, r);\n    }\n\
    \    return ans;\n}\nstruct GiftDerangement {\n    int satisfied;\n    std::vector<int>\
    \ recipient;\n};\ninline std::optional<GiftDerangement> maximize_receiving_preferences(const\
    \ std::vector<int> &wish) {\n    int n = detail::size(wish.size());\n    std::vector<int>\
    \ p(n, -1), owner(n, -1), giver, missing;\n    for (int i = 0; i < n; ++i) {\n\
    \        int j = wish[i];\n        if (j < 0 || j >= n)\n            throw std::invalid_argument(\"\
    recipient label\");\n        if (i != j && owner[j] < 0) {\n            p[i] =\
    \ j;\n            owner[j] = i;\n        }\n    }\n    if (n == 1)\n        return\
    \ {};\n    for (int i = 0; i < n; ++i) {\n        if (p[i] < 0)\n            giver.push_back(i);\n\
    \        if (owner[i] < 0)\n            missing.push_back(i);\n    }\n    int\
    \ k = static_cast<int>(giver.size());\n    if (k == 1 && giver[0] == missing[0])\
    \ {\n        int u = giver[0];\n        int j = wish[u] != u ? owner[wish[u]]\
    \ : (u ? 0 : 1);\n        p[u] = p[j];\n        p[j] = u;\n    } else if (k) {\n\
    \        std::vector<int> pos(n, -1);\n        std::vector<bool> banned(k);\n\
    \        for (int i = 0; i < k; ++i)\n            pos[missing[i]] = i;\n     \
    \   for (int i = 0; i < k; ++i)\n            if (pos[giver[i]] >= 0)\n       \
    \         banned[(pos[giver[i]] - i + k) % k] = true;\n        int shift = 0;\n\
    \        while (shift < k && banned[shift])\n            ++shift;\n        if\
    \ (shift == k)\n            throw std::logic_error(\"derangement shift\");\n \
    \       for (int i = 0; i < k; ++i)\n            p[giver[i]] = missing[(i + shift)\
    \ % k];\n    }\n    int satisfied = 0;\n    for (int i = 0; i < n; ++i)\n    \
    \    satisfied += p[i] == wish[i];\n    return GiftDerangement{satisfied, std::move(p)};\n\
    }\n// Count permutations of [0,N) in which exactly K values x are followed immediately\
    \ by x+1.\ninline std::uint32_t count_exact_preserved_adjacencies(int n, int k)\
    \ {\n    if (n < 0 || n > 100000000 || k < 0)\n        throw std::invalid_argument(\"\
    n/k\");\n    if (!n)\n        return k == 0;\n    if (k >= n)\n        return\
    \ 0;\n    constexpr std::uint64_t M = 1000000007;\n    std::vector<std::uint64_t>\
    \ f(n + 1, 1), g(n + 1, 1);\n    for (int i = 1; i <= n; ++i)\n        f[i] =\
    \ f[i - 1] * i % M;\n    auto base = f[n];\n    for (auto t = M - 2; t; t /= 2)\
    \ {\n        if (t % 2)\n            g[n] = g[n] * base % M;\n        base = base\
    \ * base % M;\n    }\n    for (int i = n; i > 0; --i)\n        g[i - 1] = g[i]\
    \ * i % M;\n    auto choose = [&](int a, int b) { return f[a] * g[b] % M * g[a\
    \ - b] % M; };\n    std::uint64_t ans = 0;\n    for (int j = k; j < n; ++j) {\n\
    \        auto s = choose(j, k) * choose(n - 1, j) % M * f[n - j] % M;\n      \
    \  ans = (ans + ((j - k) % 2 ? M - s : s)) % M;\n    }\n    return static_cast<std::uint32_t>(ans);\n\
    }\ninline std::vector<std::int64_t> starting_credit_for_all_rotations(const std::vector<int>\
    \ &delta) {\n    int n = detail::size(delta.size());\n    std::vector<std::int64_t>\
    \ p(2 * n + 1), ans(n);\n    if (!n)\n        return ans;\n    for (int i = 0;\
    \ i < 2 * n; ++i)\n        p[i + 1] = p[i] + delta[i % n];\n    std::deque<int>\
    \ q;\n    for (int i = 1; i < 2 * n; ++i) {\n        while (!q.empty() && p[q.back()]\
    \ >= p[i])\n            q.pop_back();\n        q.push_back(i);\n        int l\
    \ = i - n;\n        if (l >= 0) {\n            while (q.front() <= l)\n      \
    \          q.pop_front();\n            ans[l] = std::max<std::int64_t>(0, p[l]\
    \ - p[q.front()]);\n        }\n    }\n    return ans;\n}\ninline std::uint64_t\
    \ count_preimages_of_best_reversal(const std::vector<int> &p) {\n    detail::permutation(p);\n\
    \    int n = static_cast<int>(p.size());\n    if (!n)\n        return 1;\n   \
    \ std::uint64_t ways = 0;\n    for (int i = 0; i < n && p[i] == i; ++i)\n    \
    \    ways += std::max(1, n - i - 1);\n    return ways;\n}\nstruct PointwiseMaxDecomposition\
    \ {\n    std::vector<int> first, second;\n};\ninline std::optional<PointwiseMaxDecomposition>\n\
    decompose_into_pointwise_max_permutations(const std::vector<int> &a) {\n    int\
    \ n = detail::size(a.size());\n    std::vector<int> p(n, -1), q(n, -1), cnt(n);\n\
    \    std::set<int> freep, freeq;\n    for (int i = 0; i < n; ++i) {\n        freep.insert(i);\n\
    \        freeq.insert(i);\n    }\n    for (int i = 0; i < n; ++i) {\n        int\
    \ x = a[i];\n        if (x < 0 || x >= n || cnt[x] == 2)\n            return {};\n\
    \        if (cnt[x]++ == 0) {\n            p[i] = x;\n            freep.erase(x);\n\
    \        } else {\n            q[i] = x;\n            freeq.erase(x);\n      \
    \  }\n    }\n    auto fill = [&](std::vector<int> &v, std::set<int> &unused) {\n\
    \        std::vector<Swap> slots;\n        for (int i = 0; i < n; ++i)\n     \
    \       if (v[i] < 0)\n                slots.emplace_back(a[i], i);\n        std::sort(slots.begin(),\
    \ slots.end());\n        for (auto [x, i] : slots) {\n            auto it = unused.upper_bound(x);\n\
    \            if (it == unused.begin())\n                return false;\n      \
    \      --it;\n            v[i] = *it;\n            unused.erase(it);\n       \
    \ }\n        return true;\n    };\n    if (!fill(p, freep) || !fill(q, freeq))\n\
    \        return {};\n    return PointwiseMaxDecomposition{std::move(p), std::move(q)};\n\
    }\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: daily/algorithm/OrderingRepairPlans.hpp
  requiredBy:
  - tests/sequence_transforms/final_permutation_families.cpp
  timestamp: '2026-12-25 02:35:38+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderingRepairPlans.hpp
layout: document
title: "\u56FA\u5B9A\u70B9\u3092\u542B\u3080\u5217\u306E\u4FEE\u5FA9\u3068\u7F6E\u63DB\
  \u5236\u7D04\u306E\u5206\u89E3"
---

名前空間 `eez::daily::arrangement`。区間は半開、添字は0始まり。値の上限を必要とする API は該当節に明記する。

~~~cpp
#include "daily/algorithm/OrderingRepairPlans.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(count_exact_preserved_adjacencies(3,2)==1);
    assert(decompose_into_pointwise_max_permutations({1,1,2}));
}
~~~

<a id="strict-order-replacements-with-fixed-positions"></a>

## 固定位置を保って整数列を狭義増加に直す

固定位置以外を任意の整数に置き換えられる。元の列を狭義増加にする最小変更個数を求める。

`strict_replacements_with_anchors(a,fixed)`：不可能なら nullopt。変更後の値域は数学的な整数全体。

$B_i=A_i-i$ に変換すると、残す項の値が非減少であれば、隙間を整数で埋められる。固定点が逆転すれば不可能。固定点で挟んだ各区間で、両端の範囲にある $B_i$ の最長非減少部分列を残す。値バンクからしか取れない置き換えではない。[CF1437 E](https://codeforces.com/problemset/problem/1437/E)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="reverse-one-interval-for-maximum-dot-product"></a>

## 1区間反転後の内積を最大化

等長の2列に対し、片方の高々1つの区間を反転した後の内積を最大化する。

`maximize_dot_after_reversal(a,b)`：最適な内積と半開区間。無操作は空区間。

奇・偶の中心から区間を広げる。両端 $l,r$ を追加したときの増分は $(A_r-A_l)(B_l-B_r)$ で、各区間を定数時間で評価できる。$N\le6000$、入力各項の絶対値は $10^6$ 以下を検査し、全積・内積を64ビット符号付きで正確に表す。[CF1519 D](https://codeforces.com/problemset/problem/1519/D)。時間 $O(N^2)$、追加空間 $O(1)$。

<a id="assign-directed-values-to-permutation-slots"></a>

## 各項を片側にだけ動かして置換へ割り当てる

各要素を減らすだけ、または増やすだけに許したとき、全体を1,…,Nの置換にできるか求める。

`one_sided_permutation_slots(a,may_decrease)`：可否と元位置ごとの割当値。元の値は任意の int。

減少のみの要素が大きい目標を、増加のみの要素が小さい目標を受け取っていれば、両者を入れ替えても制約を壊さない。従って小さい目標を前者が一括で取ってよい。各集合内の目標も元値の昇順に割り当てられるので、構成結果の境界を調べれば必要十分。[CF1607 D](https://codeforces.com/problemset/problem/1607/D)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="all-shortest-contiguous-erasures-for-sorting"></a>

## 1区間を消して非減少にする最短区間を列挙

重複可の列に対し、ある区間を除くと残りが非減少になる最短区間をすべて求める。

`shortest_erasures_for_sorted_remainder(a)`：最短の半開区間列。既に整列済みなら代表 [0,0) のみ。

残す形は非減少な接頭辞・接尾辞の連結だけ。接頭辞を徐々に長くすると、末尾と矛盾しない最小の接尾辞開始位置は左に戻らない。2ポインタで各左端の最短削除を調べ、全体最短のみ残す。[LC1574](https://leetcode.com/problems/shortest-subarray-to-be-removed-to-make-array-sorted/)。時間 $O(N)$、出力を除く空間 $O(1)$。

<a id="maximize-satisfied-gift-wishes-without-self"></a>

## 固定点を禁止した順列で指定写像との一致数を最大化

各添字 i の希望値 A[i] に対し、P[i]≠i の順列 P を割り当て、P[i]=A[i] となる添字数を最大化する。

`maximize_receiving_preferences(wish)`：達成人数と実際の完全順列。自分希望・重複希望も許す。

希望を満たせる異なる宛先ごとに1人を採用する。余った送り手・受け手が2人以上なら、それぞれをID順に並べ、自己一致を起こさない巡回シフトを取る。集合が違えば禁止シフト数は人数未満、同じなら0以外のシフトが使える。最後1人が自己一致なら、その人の希望を取った人と交換して得点を保つ。希望も自分なら他の採用1件を譲る必要があり、その1件だけを犠牲にする。[CF1530 D](https://codeforces.com/problemset/problem/1530/D)。時間・空間 $O(N)$。

<a id="count-exact-preserved-successions"></a>

## P[i+1]=P[i]+1 となる箇所がちょうど K 個の順列数

0,…,N−1 を並べ替え、x の直後が x+1 になる x の個数がちょうど K となる置換を数える。

`count_exact_preserved_adjacencies(n,k)`：1,000,000,007 を法とする総数。逆向き隣接は数えない。

$j$ 本の隣接を必須とすると、連続した必須辺は1ブロックに縮まり並べ方は $(N-j)!$。必須辺の選択後、二項反転により $\sum_{j=K}^{N-1}(-1)^{j-K}\binom{j}{K}\binom{N-1}{j}(N-j)!$。時間・空間 $O(N)$（法は固定）。空置換は $K=0$ に1通り。

<a id="initial-credit-of-each-cyclic-event-order"></a>

## 円環上の各始点で全接頭辞和を非負にする最小初期値

符号付き整数列を任意の始点から一周読み込む。各始点で途中の累積和が負にならない最小の非負初期値を求める。

`starting_credit_for_all_rotations(delta)`：全開始位置の必要残高。0の位置は手持ちなしで完走可能。

列を2周に展開して累積和 $S$ を作る。開始 $i$ の不足分は $\max(0,S_i-\min_{i<j\le i+N}S_j)$。長さ $N$ の窓の最小値を単調両端キューで保つ。各添字は1回ずつ入出するため時間・空間 $O(N)$。

<a id="count-preimages-of-optimal-single-reversal"></a>

## 辞書順最小の1反転で指定置換になる元列を数える

元置換で辞書順最小となる1区間反転を選んだ結果が P になるような元置換を数える。

`count_preimages_of_best_reversal(p)`：法を取らない正確な64ビット総数。空列は恒等1通りとする。

整列済みでなければ最初の不一致位置 $i$ にラベル $i$ を持ってくる反転が唯一最良。逆に目標の固定接頭辞の位置 $i$ と任意の右端 $r>i$ を反転すると、最良1手で元に戻る異なる前状態になる。恒等置換自身も一度だけ足す。従って固定接頭辞を走査するだけでよい。[ARC219 B 解説](https://atcoder.jp/contests/arc219/editorial/20148)。時間 $O(N)$、置換検査込み空間 $O(N)$。

<a id="decompose-pointwise-maximum-of-permutations"></a>

## 指定列を2置換の位置ごとの最大値に分解

整数列 A について、max(P[i],Q[i])=A[i] を満たす2つの0始まり置換を求める。

`decompose_into_pointwise_max_permutations(a)`：P,Q の1組。存在しなければ nullopt。

同値の出現は2個まで。1つ目では上の行、2つ目では下の行へその値を確定する。1回だけの値はどちらに置いても、2行に共通して残る欠番と組み合わせる条件は変わらない。各行の空位置には元値以下の未使用値が必要。上限の小さい位置から処理し、上限以下の最大未使用値を割り当てる（可行割当からの交換で貪欲を維持できる）。[CF1768 C](https://codeforces.com/problemset/problem/1768/C)。時間 $O(N\log N)$、空間 $O(N)$。
