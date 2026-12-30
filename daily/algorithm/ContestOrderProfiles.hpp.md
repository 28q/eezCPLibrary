---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/contest_order_profiles.cpp
    title: tests/sequence_transforms/contest_order_profiles.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ContestOrderProfiles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContestOrderProfiles.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ContestOrderProfiles.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ContestOrderProfiles.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContestOrderProfiles.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <numeric>\n#include <optional>\n#include <set>\n\nnamespace eez::daily::arrangement\
    \ {\ninline std::vector<int> apply_prefix_sort_schedule(std::vector<int> p,\n\
    \                                                   const std::vector<std::pair<int,\
    \ bool>> &ops) {\n    int n = detail::size(p.size());\n    std::vector<std::pair<int,\
    \ bool>> stack;\n    for (auto [r, asc] : ops) {\n        if (r < 0 || r > n)\n\
    \            throw std::invalid_argument(\"prefix length\");\n        if (r <=\
    \ 1)\n            continue;\n        while (!stack.empty() && stack.back().first\
    \ <= r)\n            stack.pop_back();\n        stack.emplace_back(r, asc);\n\
    \    }\n    if (stack.empty())\n        return p;\n    int len = stack.front().first;\n\
    \    std::vector<int> a(p.begin(), p.begin() + len);\n    std::sort(a.begin(),\
    \ a.end());\n    int lo = 0, hi = len;\n    stack.emplace_back(0, true);\n   \
    \ for (std::size_t t = 0; t + 1 < stack.size(); ++t)\n        for (int i = stack[t].first;\
    \ i > stack[t + 1].first;) {\n            p[--i] = stack[t].second ? a[--hi] :\
    \ a[lo++];\n        }\n    return p;\n}\nclass CollectingNumberRounds {\n    std::vector<int>\
    \ p, at;\n    int count;\n    int broken(int x) const { return x >= 0 && x + 1\
    \ < (int)at.size() && at[x] > at[x + 1]; }\n\n  public:\n    explicit CollectingNumberRounds(std::vector<int>\
    \ a) : p(std::move(a)), at(p.size()), count(!p.empty()) {\n        detail::permutation(p);\n\
    \        for (int i = 0; i < (int)p.size(); ++i)\n            at[p[i]] = i;\n\
    \        for (int i = 0; i + 1 < (int)p.size(); ++i)\n            count += broken(i);\n\
    \    }\n    int rounds() const { return count; }\n    int swap_positions(int i,\
    \ int j) {\n        int n = static_cast<int>(p.size());\n        if (i < 0 ||\
    \ j < 0 || i >= n || j >= n)\n            throw std::out_of_range(\"position\"\
    );\n        std::array<int, 4> x{p[i] - 1, p[i], p[j] - 1, p[j]};\n        std::sort(x.begin(),\
    \ x.end());\n        auto stop = std::unique(x.begin(), x.end());\n        for\
    \ (auto it = x.begin(); it != stop; ++it)\n            count -= broken(*it);\n\
    \        std::swap(at[p[i]], at[p[j]]);\n        std::swap(p[i], p[j]);\n    \
    \    for (auto it = x.begin(); it != stop; ++it)\n            count += broken(*it);\n\
    \        return count;\n    }\n};\ninline bool reverse_between_equal_endpoints(const\
    \ std::vector<int> &a, const std::vector<int> &b) {\n    if (a.size() != b.size())\n\
    \        return false;\n    if (a.empty())\n        return true;\n    if (a.front()\
    \ != b.front())\n        return false;\n    auto signature = [](const auto &x)\
    \ {\n        std::vector<Swap> e;\n        for (std::size_t i = 1; i < x.size();\
    \ ++i)\n            e.emplace_back(std::minmax(x[i - 1], x[i]));\n        std::sort(e.begin(),\
    \ e.end());\n        return e;\n    };\n    return signature(a) == signature(b);\n\
    }\ninline std::vector<std::vector<int>> sort_by_reversing_packet_order(std::vector<int>\
    \ p) {\n    detail::permutation(p);\n    int n = static_cast<int>(p.size());\n\
    \    std::vector<std::vector<int>> ans;\n    std::vector<int> at(n), work(n);\n\
    \    for (;;) {\n        for (int i = 0; i < n; ++i)\n            at[p[i]] = i;\n\
    \        int x = 0;\n        while (x + 1 < n && at[x] < at[x + 1])\n        \
    \    ++x;\n        if (x + 1 >= n)\n            break;\n        int l = at[x +\
    \ 1], r = at[x], mid = r;\n        while (mid > 0 && p[mid - 1] + 1 == p[mid])\n\
    \            --mid;\n        std::vector<int> lens;\n        int last = 0;\n \
    \       for (int bound : {l, mid, r + 1, n})\n            if (bound > last) {\n\
    \                lens.push_back(bound - last);\n                last = bound;\n\
    \            }\n        int end = n, w = 0;\n        for (auto it = lens.rbegin();\
    \ it != lens.rend(); ++it) {\n            std::copy(p.begin() + end - *it, p.begin()\
    \ + end, work.begin() + w);\n            end -= *it;\n            w += *it;\n\
    \        }\n        ans.push_back(std::move(lens));\n        p.swap(work);\n \
    \   }\n    return ans;\n}\nstruct RewardedShortestSort {\n    int swaps = 0, reward\
    \ = 0;\n};\ninline RewardedShortestSort maximize_same_color_shortest_swaps(const\
    \ std::vector<int> &p,\n                                                     \
    \          const std::vector<int> &color,\n                                  \
    \                             int cycle_limit = 1800) {\n    detail::permutation(p);\n\
    \    if (p.size() != color.size() || cycle_limit < 1)\n        throw std::invalid_argument(\"\
    colors/limit\");\n    int n = static_cast<int>(p.size());\n    std::vector<char>\
    \ seen(n);\n    RewardedShortestSort ans;\n    for (int i = 0; i < n; ++i)\n \
    \       if (!seen[i]) {\n            std::vector<int> c;\n            for (int\
    \ v = i; !seen[v]; v = p[v]) {\n                c.push_back(color[v]);\n     \
    \           seen[v] = true;\n            }\n            int k = static_cast<int>(c.size());\n\
    \            ans.swaps += k - 1;\n            if (k < 2)\n                continue;\n\
    \            if (k > cycle_limit)\n                throw std::length_error(\"\
    cycle limit\");\n            std::vector<std::vector<int>> dp(k + 1, std::vector<int>(k\
    \ + 1));\n            std::map<int, std::vector<int>> ids;\n            for (int\
    \ l = k - 1; l >= 0; --l) {\n                auto &same = ids[c[l]];\n       \
    \         for (int r = l + 1; r <= k; ++r) {\n                    int val = dp[l\
    \ + 1][r];\n                    for (auto it = same.rbegin(); it != same.rend()\
    \ && *it < r; ++it) {\n                        int h = *it;\n                \
    \        val = std::max(val, 1 + dp[l + 1][h] + dp[h][r]);\n                 \
    \   }\n                    dp[l][r] = val;\n                }\n              \
    \  same.push_back(l);\n            }\n            ans.reward += dp[0][k];\n  \
    \      }\n    return ans;\n}\ninline int best_fixed_window_sort(const std::vector<int>\
    \ &p, int k) {\n    detail::permutation(p);\n    int n = static_cast<int>(p.size());\n\
    \    if (k < 1 || k > n)\n        throw std::invalid_argument(\"window\");\n \
    \   int streak = 0;\n    for (int i = 0; i < n; ++i) {\n        streak = (i &&\
    \ p[i] > p[i - 1]) ? streak + 1 : 1;\n        if (streak >= k)\n            return\
    \ i - k + 1;\n    }\n    int s = n - k;\n    if (!s)\n        return s;\n    int\
    \ lo = s - 1;\n    while (lo > 0 && p[lo - 1] < p[lo])\n        --lo;\n    int\
    \ mn = std::numeric_limits<int>::max();\n    for (int end = s; end <= n; ++end)\
    \ {\n        if (end > s)\n            mn = std::min(mn, p[end - 1]);\n      \
    \  int l = end - k;\n        if (l >= lo && l < s && mn > p[s - 1])\n        \
    \    return l;\n    }\n    return s;\n}\nstruct OrderExtremes {\n    std::vector<int>\
    \ least, greatest;\n};\ninline std::optional<OrderExtremes> permutations_with_prefix_maxima(const\
    \ std::vector<int> &q) {\n    int n = detail::size(q.size());\n    std::set<int>\
    \ low, high;\n    OrderExtremes ans;\n    int prev = -1;\n    for (int i = 0;\
    \ i < n; ++i)\n        low.insert(i);\n    high = low;\n    for (int x : q) {\n\
    \        if (x < prev || x < 0 || x >= n)\n            return {};\n        if\
    \ (x > prev) {\n            if (!low.erase(x) || !high.erase(x))\n           \
    \     return {};\n            ans.least.push_back(x);\n            ans.greatest.push_back(x);\n\
    \        } else {\n            auto a = low.begin(), b = high.lower_bound(x);\n\
    \            if (a == low.end() || *a >= x || b == high.begin())\n           \
    \     return {};\n            --b;\n            ans.least.push_back(*a);\n   \
    \         ans.greatest.push_back(*b);\n            low.erase(a);\n           \
    \ high.erase(b);\n        }\n        prev = x;\n    }\n    return ans;\n}\ninline\
    \ std::vector<int> maximum_prefix_or_order(const std::vector<std::uint64_t> &a)\
    \ {\n    int n = detail::size(a.size());\n    std::vector<int> ans;\n    std::vector<char>\
    \ used(n);\n    std::uint64_t cur = 0;\n    for (;;) {\n        auto best = cur;\n\
    \        int pick = -1;\n        for (int i = 0; i < n; ++i)\n            if (!used[i]\
    \ && (cur | a[i]) > best) {\n                best = cur | a[i];\n            \
    \    pick = i;\n            }\n        if (pick < 0)\n            break;\n   \
    \     ans.push_back(pick);\n        used[pick] = true;\n        cur = best;\n\
    \    }\n    for (int i = 0; i < n; ++i)\n        if (!used[i])\n            ans.push_back(i);\n\
    \    return ans;\n}\ninline std::vector<int> alternating_priority_neighborhood_draft(const\
    \ std::vector<int> &priority, int k) {\n    detail::permutation(priority);\n \
    \   if (k < 0)\n        throw std::invalid_argument(\"negative neighborhood\"\
    );\n    int n = static_cast<int>(priority.size());\n    std::vector<int> at(n),\
    \ pre(n), nxt(n), team(n, -1);\n    for (int i = 0; i < n; ++i) {\n        at[priority[i]]\
    \ = i;\n        pre[i] = i - 1;\n        nxt[i] = i + 1;\n    }\n    int who =\
    \ 0;\n    for (int x = n - 1; x >= 0; --x) {\n        int j = at[x];\n       \
    \ if (team[j] >= 0)\n            continue;\n        int l = j, r = j;\n      \
    \  for (int t = 0; t < k && pre[l] >= 0; ++t)\n            l = pre[l];\n     \
    \   for (int t = 0; t < k && nxt[r] < n; ++t)\n            r = nxt[r];\n     \
    \   for (int h = l;; h = nxt[h]) {\n            team[h] = who;\n            if\
    \ (h == r)\n                break;\n        }\n        if (pre[l] >= 0)\n    \
    \        nxt[pre[l]] = nxt[r];\n        if (nxt[r] < n)\n            pre[nxt[r]]\
    \ = pre[l];\n        who ^= 1;\n    }\n    return team;\n}\ninline std::vector<std::vector<int>>\
    \ restore_unordered_triple_windows(int n,\n                                  \
    \                                    std::vector<std::array<int, 3>> rows) {\n\
    \    if (n < 0 || n > 100000000)\n        throw std::invalid_argument(\"n\");\n\
    \    if (rows.size() != static_cast<std::size_t>(std::max(0, n - 2)))\n      \
    \  return {};\n    if (n < 3) {\n        std::vector<int> a(n);\n        std::iota(a.begin(),\
    \ a.end(), 0);\n        std::vector<std::vector<int>> out;\n        do {\n   \
    \         out.push_back(a);\n        } while (std::next_permutation(a.begin(),\
    \ a.end()));\n        return out;\n    }\n    std::vector<std::vector<int>> meet(n);\n\
    \    std::map<Swap, std::vector<int>> path;\n    for (int t = 0; t < n - 2; ++t)\
    \ {\n        auto &row = rows[t];\n        std::sort(row.begin(), row.end());\n\
    \        if (row[0] < 0 || row[2] >= n || row[0] == row[1] || row[1] == row[2])\n\
    \            return {};\n        for (int k = 0; k < 3; ++k) {\n            if\
    \ (meet[row[k]].size() >= 3)\n                return {};\n            meet[row[k]].push_back(t);\n\
    \            auto &opts = path[std::minmax(row[(k + 1) % 3], row[(k + 2) % 3])];\n\
    \            if (opts.size() >= 2)\n                return {};\n            opts.push_back(row[k]);\n\
    \        }\n    }\n    std::vector<int> ends;\n    for (int i = 0; i < n; ++i)\
    \ {\n        if (meet[i].empty())\n            return {};\n        if (meet[i].size()\
    \ == 1)\n            ends.push_back(i);\n    }\n    if (ends.size() != (n == 3\
    \ ? 3U : 2U))\n        return {};\n    std::vector<std::vector<int>> out;\n  \
    \  for (int first : ends) {\n        auto row = rows[meet[first][0]];\n      \
    \  for (int second : row)\n            if (second != first) {\n              \
    \  int third = row[0] ^ row[1] ^ row[2] ^ first ^ second;\n                std::vector<int>\
    \ v{first, second, third};\n                std::vector<char> used(n);\n     \
    \           used[first] = used[second] = used[third] = true;\n               \
    \ while ((int)v.size() < n) {\n                    auto &opt = path[std::minmax(v[v.size()\
    \ - 2], v.back())];\n                    int next = -1;\n                    for\
    \ (int x : opt)\n                        if (!used[x])\n                     \
    \       next = x;\n                    if (next < 0)\n                       \
    \ break;\n                    v.push_back(next);\n                    used[next]\
    \ = true;\n                }\n                if ((int)v.size() == n)\n      \
    \              out.push_back(std::move(v));\n            }\n    }\n    std::sort(out.begin(),\
    \ out.end());\n    out.erase(std::unique(out.begin(), out.end()), out.end());\n\
    \    return out;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: daily/algorithm/ContestOrderProfiles.hpp
  requiredBy:
  - tests/sequence_transforms/contest_order_profiles.cpp
  timestamp: '2026-12-25 02:34:35+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ContestOrderProfiles.hpp
layout: document
title: "\u9806\u4F4D\u30FB\u63A5\u982D\u8F9E\u30BD\u30FC\u30C8\u30FB\u5024\u306E\u7981\
  \u6B62\u6761\u4EF6\u4ED8\u304D\u7F6E\u63DB\u69CB\u6210"
---

`eez::daily::arrangement`。位置・置換のラベルは0始まり。最短手数と構成手数を区別する。

~~~cpp
#include "daily/algorithm/ContestOrderProfiles.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto a=permutations_with_prefix_maxima({2,2,2}); assert(a && a->greatest[1]==1);
    CollectingNumberRounds r({2,0,1}); assert(r.rounds()==2);
}
~~~

<a id="scheduled-sorts-of-prefixes"></a>

## 指定順の接頭辞昇順・降順ソートを一括処理

各指示 (r,asc) で先頭 r 個を昇順または降順に整列した最終列を求める。

`apply_prefix_sort_schedule(p,ops)`：重複可能な最終列。

後の長い接頭辞が、それ以前の内包ソートを上書きする。単調スタックで右端が減少する操作だけ残し、最長部分の値を1回だけソートする。各操作が最後に触る位置を右から埋め、昇順なら最大、降順なら最小を取り出す。[CF631 C](https://codeforces.com/problemset/problem/631/C)。時間 $O(N\log N+M)$、空間 $O(N+M)$。

<a id="swap-updates-on-collecting-passes"></a>

## 点交換ごとの値の昇順取得に必要な左からの走査回数

置換を左から繰り返し走査し、未収集の最小ラベルだけ拾う。任意の2位置を交換するたびに必要走査回数を求める。

`CollectingNumberRounds(p).swap_positions(i,j)`：初期化後は1回の交換あたり定数時間で回答。

空列は0回。ほかは1に「ラベル $v+1$ が $v$ より左にある組」の数を加えた値。交換するラベルに隣り合う高々4組だけを、重複除去して再測定する。`rounds()` は更新しない問い合わせ。[CSES 2217](https://cses.fi/problemset/task/2217/)。初期時間・空間 $O(N)$、更新・参照 $O(1)$。

<a id="reverse-intervals-with-equal-ends"></a>

## 値が等しい両端の間だけ反転する

各手で両端の値が等しい区間の全体を逆順にする。2列が相互に変形可能か判定する。

`reverse_between_equal_endpoints(a,b)`：到達の必要十分条件。最小回数のAPIではない。

先頭値と、隣接値の**無向**対の多重集合は不変。逆に同じ多重グラフの同じ始点からのオイラー路は、閉じた部分路の反転を繰り返して一致させられる。次に合わせたい辺が逆向きなら直前までの閉路を反転し、同方向だけならその辺をまたぐ閉路を先に反転して帰着する。以降は一致した辺を除いて帰納。[ARC216 E 公式証明](https://atcoder.jp/contests/arc216/editorial/17810)の固定操作部分。時間 $O(N\log N)$、空間 $O(N)$。

<a id="sort-deck-by-reversing-packet-order"></a>

## 連続区間内の順序を保つ区間列反転による順列整列

置換を毎回複数の連続束に区切り、束の順序だけを逆転させて整列する。

`sort_by_reversing_packet_order(p)`：各回2～4束の長さ。非空列で N−1 回以下、最短とは限らない。

未整列なら $x+1$ が $x$ より左にある $x$ がある。$x+1$ から始まる束と、$x$ で終わる束を隣接させて切り、前後の余りも各1束にする。束順を逆にすれば $x,x+1$ がつながる。すでに連続した値を切らないよう $x$ で終わる連続 run 全体を残すため、正しい隣接が毎回1個以上増える。[CF1427 D](https://codeforces.com/problemset/problem/1427/D)。時間 $O(N^2)$、出力込み空間 $O(N)$。

<a id="maximize-colored-swaps-among-shortest-sorts"></a>

## 任意交換の最短整列手順における同色位置交換数の最大化

置換と位置の色に対し、全交換回数を最小化し、その条件下で同色位置間の交換数を最大化する。

`maximize_same_color_shortest_swaps(p,color,cycle_limit=1800)`：最短手数とその中の最高得点。

最短交換は毎回1サイクルを2個に分けるので、初期サイクルごとに独立。各サイクルを円に並べると最短交換の集合は非交差木である。同色辺が同じ左端に重なれば、左端の等しい辺を同色上の鎖に置き換えられる。区間 DP は左端を使わない場合か、同色の $h$ を結んで残る2区間に分ける場合を比較する。[ARC204 B 解説](https://atcoder.jp/contests/arc204/editorial/13679)の剰余色を任意の色へ拡張。長さ $S$ のサイクル中の最大同色個数を $F$ として各 $O(S^2F)$、空間 $O(N+\max S^2)$。長さ上限を超えると `length_error`。

<a id="maximize-after-one-fixed-window-sort"></a>

## 指定長の窓を必ず1つソートして辞書順最大化

置換の連続 K 項を必ず1回昇順にする。得られる最大の列を実現する左端を求める。

`best_fixed_window_sort(p,k)`：最適な窓の0始まり左端。

既に昇順の窓があれば元の列が答え。なければ末尾窓の左端 $s=N-K$ より前は変えない候補だけでよい。$s$ より早く始めるなら、そこから $s$ の手前まで昇順かつその最後の値が窓中の後続より小さい必要がある。このとき変更は $s$ 以降の昇順ソートであり、短いほど辞書順で悪くならない。前方 run と累積最小で最短候補を選ぶ。[ARC165 B 解説](https://atcoder.jp/contests/arc165/editorial/7174)。時間 $O(N)$、置換検査込み空間 $O(N)$。

<a id="extreme-permutations-for-prefix-maxima"></a>

## 接頭辞最大値列を指定した辞書順最小・最大置換

指定の各接頭辞最大値をもつ置換の辞書順最小・最大を求める。

`permutations_with_prefix_maxima(q)`：両極端の置換。矛盾があれば nullopt。

最大が増える位置は強制。停滞位置では、現在の最大未満の未使用値を1つ選ぶ。将来の制限はゆるくなる一方なので、許された最小または最大を今取っても後で残りを使える。2つの順序付き集合で別々に復元する。[CF1506 E](https://codeforces.com/problemset/problem/1506/E)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="maximize-prefix-or-by-reordering"></a>

## 累積ビットOR列を辞書順最大にする並べ替え

非負64ビット整数の列を並べ替え、各接頭辞のORを並べた列を辞書順最大化する。

`maximum_prefix_or_order(a)`：元位置の置換。同じ最大ORを作る順序は任意。

次の OR を最大にする要素を貪欲に取る。同点だった別要素はこの OR の部分集合になり、その後の OR を増やせないので同点選択は影響しない。増加のたびに新しいビットが1つ以上立つため最大64巡で、残りを入力順で追加できる。[CF1742 G](https://codeforces.com/problemset/problem/1742/G)。ビット長 $W=64$ として時間 $O(NW)$、空間 $O(N)$。

<a id="draft-remaining-neighbors-of-strongest"></a>

## 残存最大要素とその左右 K 個以内を削除する交互操作の所属

相異なる値の列から、残存最大要素とその左右の残存要素を各 K 個まで削除する。削除を交互のラベル0,1で記録し、各要素の削除ラベルを求める。

`alternating_priority_neighborhood_draft(priority,k)`：元の各位置のチーム（0または1）。

順位の降順に生存している最大者を選ぶ。元位置上の双方向リンクで左右に進み、選んだ連をまとめて切り離す。一度通った候補は同じ手で消えるので全手を合わせても線形。[CF1154 E](https://codeforces.com/problemset/problem/1154/E)。時間・空間 $O(N)$。

<a id="restore-permutation-from-unordered-triples"></a>

## 連続3項の値集合の多重集合から順列を復元

置換の全長3窓を、窓内・窓間ともに順序を捨てて受け取る。条件を満たすすべての置換を復元する。

`restore_unordered_triple_windows(n,rows)`：復元候補（逆向きも別）。壊れた入力には空集合。

長さ4以上なら出現1回のラベルが両端。片端から選んで最初の窓の残り2項の順を試す。既知末尾2項を含む窓は高々2個で、次に使える未訪問値は高々1個。相異なる $N$ 項が得られればそこに現れる $N-2$ 個の窓も相異なり入力をすべて使う。短い場合は空窓や全6通りも含め別処理。[CF1255 C](https://codeforces.com/problemset/problem/1255/C)。高々6候補、時間 $O(N\log N)$、空間 $O(N)$。
