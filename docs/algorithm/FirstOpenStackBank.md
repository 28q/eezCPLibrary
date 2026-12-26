---
title: 左の空きへ積み右の非空から下ろすスタック列を管理
documentation_of: ../../daily/algorithm/FirstOpenStackBank.hpp
---

等しい容量のスタックが左から無限に並ぶ。空きのある一番左へ積む操作、右端の非空スタックから取り出す操作、指定スタックから取り出す操作を実行する。

## API

`eez::daily::FirstOpenStackBank(capacity); push(x); pop(); pop_at(i)`

取り出した値を返し、該当スタックが空または未使用なら `nullopt`。 容量は正でなければ `invalid_argument`。指定位置は 0 始まり。空の末尾スタックは自動破棄する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 一連の $Q$ 操作の時間 $O(Q\log(Q+2))$、領域 $O(Q)$。

## 使用例

~~~cpp
#include "daily/algorithm/FirstOpenStackBank.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    FirstOpenStackBank q(2); q.push(1); q.push(2); q.push(3); assert(q.pop_at(0)==2); q.push(4); assert(q.pop()==3 && q.pop()==4);
}
~~~

## 成立する理由

現存スタックのうち非満杯の添字を平衡木に保持し、最小添字への追加を実現する。末尾から空スタックを除けば通常の取り出し先は末尾でよい。空になった末尾の破棄は、一度のスタック生成につき一回まで。

**関連問題：** [LC1172](https://leetcode.com/problems/dinner-plate-stacks/)
