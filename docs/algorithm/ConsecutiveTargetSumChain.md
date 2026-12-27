---
title: 指定した和を順に持つ隣接区間列を復元する
documentation_of: ../../daily/algorithm/ConsecutiveTargetSumChain.hpp
---

整数列と目標和の列が与えられる。空でない区間を隙間なく順に取り、それぞれの和が指定順になる境界列を一つ求める。

## API

`eez::daily::consecutive_target_sum_chain(values,targets)`

0 始まりの境界列を辞書順最小で返す。実現不能なら nullopt。 負値・0・負の目標和を許す。目標列が空なら境界 {0}。入力列の値は int、目標は int64_t。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $K>0$ で $O(NK\log N)$ 時間、復元用に $O(NK)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ConsecutiveTargetSumChain.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=consecutive_target_sum_chain({1,-1,2,3},{0,2,3}); assert((q && *q==std::vector<int>{0,2,3,4}));
}
~~~

## 成立する理由

右端から順に実現可能な次の境界を記録する。累積和が現在値＋今回の目標と一致する厳密に後方の境界のうち、残りも達成可能な最小位置を使えば辞書順最小が得られる。

**関連問題：** [ABC265D](https://atcoder.jp/contests/abc265/tasks/abc265_d)
