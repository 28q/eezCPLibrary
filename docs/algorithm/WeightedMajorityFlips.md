---
title: 局所多数決を反転して重み付き多数を実現する最小変更数
documentation_of: ../../daily/algorithm/WeightedMajorityFlips.hpp
---

各箱に A 個体・B 個体と重みがある。1 手で B の 1 個を A に変える。箱は A の個数が B を厳密に超えるとその重みを獲得する。 獲得重みを全体の過半数にする最少手数を求める。

## API

名前空間は `eez::daily`。`minimum_weighted_majority_flips(a,b,weight,weight_limit=2000000)`。空でも過半数は必要なので不可能な場合は `nullopt`。長さ不一致は `invalid_argument`、重み総和の上限超は `length_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/WeightedMajorityFlips.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_weighted_majority_flips(A{1,0},A{2,4},A{3,2})==1);
}
~~~

## 正当性と計算量

既に優勢な箱は無料。そうでない箱を獲得する費用は、1 回で差が 2 変わるため $\lfloor(B-A)/2\rfloor+1$。両陣営 0 の箱は獲得できない。箱内で余分に変換しても重みは増えないので、各箱を固定費用・重みの 0/1 選択として、目標重みで打ち切る DP を行う。

箱数 $N$、正の総重み $W$ として時間 $O(NW)$、追加空間 $O(W)$。重み 0 の場合は時間 $O(N)$、追加空間 $O(1)$。
