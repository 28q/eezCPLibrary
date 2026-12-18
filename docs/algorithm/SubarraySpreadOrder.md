---
title: 最大値と最小値の差で区間を数える・順位付けする
documentation_of: ../../daily/algorithm/SubarraySpreadOrder.hpp
---

整数列と、採用する連続区間の長さの範囲が与えられる。
各区間の幅を、その最大値と最小値の差とする。

幅が指定範囲に入る区間の個数、幅が上限以下の最長区間、幅の昇順で第 $k$ 番目の区間を求められる。
同じ幅の場合は半開座標 $(l,r)$ の辞書順とする。

## API

- `SubarraySpreadOrder(values)`：符号付き64ビットの静的な列を保持する。 `size()` は元の列長。
- `count_at_most(bound,min_len,max_len)`：幅が `bound` 以下の区間数。
- `count_band(lo,hi,min_len,max_len)`：幅が閉区間 $[lo,hi]$ に入る区間数。 $lo>hi$ なら $0$。
- `longest_at_most(bound,min_len,max_len)`：幅が上限以下の最長区間 `{left,right}`。同じ長さなら左端が最小。該当区間がなければ `nullopt`。
- `kth(k,min_len,max_len)`：幅順の $0$ 始まり第 $k$ 区間の `{spread,range}`。順位がなければ `nullopt`。
- `rank_of(l,r,min_len,max_len)`：指定区間の $0$ 始まり幅順位。区間長が指定範囲に入らなければ `nullopt`。

長さ制約は閉区間。既定はすべての非空区間。
最小長 $0$ や逆順の長さ帯は `std::invalid_argument`。`rank_of` に空区間・逆順・範囲外の座標を渡すと `std::out_of_range`。有効な区間で長さ帯の外なら `nullopt`。

列長は $N\le 2^{32}-1$。区間数と幅は `uint64_t`。
例えば `INT64_MIN` と `INT64_MAX` を含む区間の幅は $2^{64}-1$ になる。

## 計算量

構築・領域は $O(N)$。
個数・最長区間・指定区間の順位は最悪 $O(N)$。幅の上限が列全体の幅以上なら、`count_at_most`・`longest_at_most` は列を走査せず $O(1)$。
第 $k$ 区間は $O(NW)$。 $W$ は全体の幅の有効ビット数（最低 $1$、最大 $64$）。

二つの単調キューで、各左端に対して幅の条件を満たす最も遠い右端を求める。
区間を右に伸ばしても幅は減らないため、二つの幅上限に対する個数の差から幅帯を集計できる。
順位選択では幅を二分探索し、最後に幅が等しい区間の中から座標の順位を求める。

## 対応する問題

- [LeetCode 2762: Continuous Subarrays](https://leetcode.com/problems/continuous-subarrays/)：幅が $2$ 以下の個数。
- [LeetCode 1438: Longest Continuous Subarray With Absolute Diff Less Than or Equal to Limit](https://leetcode.com/problems/longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit/)：幅が上限以下の最長区間。
