---
title: ちょうど K 分割した最小区間和を最大化する
documentation_of: ../../daily/algorithm/MaximinContiguousParts.hpp
---

非負整数列をちょうど $K$ 個の空でない連続区間に分ける。各区間の和の最小値を最大化し、その分割も求める。

## API

`eez::daily::maximin_contiguous_parts(values,k)`

最大の最小区間和と 0・N を含む境界を返す。ようかんの切断位置は間隔列に変換する。 非空列、$1\le K\le N$。要素は非負 int。候補位置以外で切れるとはみなさない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 全要素和 $S$ として $O(N\log(S+2))$ 時間。返す境界以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MaximinContiguousParts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=maximin_contiguous_parts({7,4,5,10},3); assert(q.minimum==7);
}
~~~

## 成立する理由

全区間に要求する下限を仮定し、その和に達し次第切ると作れる区間数が最大になる。$K$ 個以上作れれば余りを結合できるので、下限について二分探索する。

**関連問題：** [典型90 001](https://atcoder.jp/contests/typical90/tasks/typical90_a)
