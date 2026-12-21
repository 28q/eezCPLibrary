---
title: 開始位置に費用がある回文分割
documentation_of: ../../daily/string/WeightedPalindromePartition.hpp
---

## 問題

小文字英字列 $S$ と各位置で区間を開始する費用・可否に対して、$S$ を空でない回文の連続区間に分割する最小費用と、分割の一例を求める。

## API

- `eez::daily::weighted_palindrome_partition(text,start_cost)`：ASCIIの `a` から `z` だけの `string_view` と、同じ長さの `span<const optional<int64_t>>` を渡す。
- `start_cost[i]` は区間の左端が $i$ のときの費用。`nullopt` はその位置からの区間開始を禁止する。先頭0も費用に含み、末尾 $N$ は費用を持たない。
- 解があれば `WeightedPalindromePartition{cost,boundaries}`。境界列は0と $N$ を含む昇順で、隣り合う境界から半開区間を得る。解がなければ `nullopt`。空列は費用0、境界は0のみ。
- 負の費用も許す。先頭の開始を禁止すると、空でない文字列に解はない。費用は $[-10^{12},10^{12}]$。文字種・費用・配列長が不正なら `invalid_argument`、文字列長が $9\times10^6$ を超えると `length_error`。

~~~cpp
#include "daily/string/WeightedPalindromePartition.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::optional<std::int64_t> costs[]{0, std::nullopt, 7, -2};
    const auto res = weighted_palindrome_partition("abba",costs);
    assert(res && res->cost == 0 && res->boundaries.size() == 2);
}
~~~

## 計算量

接頭辞から次の区間を始める最小費用を保持する。回文木の series link で、末尾回文の長さが等差になるまとまりごとに候補を集約する。
費用は左端だけで決まるので、同じ左端を表すキャッシュを再利用できる。

長さ $N$ に対して時間 $O(N\log N)$、領域 $O(N)$。$N\le1$ の場合は定数時間。

## 検証問題

- [LeetCode 132: Palindrome Partitioning II](https://leetcode.com/problems/palindrome-partitioning-ii/)（先頭の費用0、他の費用1）
