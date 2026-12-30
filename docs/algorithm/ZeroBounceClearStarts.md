---
title: 正値の減算と方向反転で全値0にする開始位置と方向
documentation_of: ../../daily/algorithm/ZeroBounceClearStarts.hpp
---

非負整数列の値0の位置から左右いずれかに進む。正の値の位置に到達するとその値を1減らして移動方向を反転する。列外へ出たときに全要素を0にできる開始条件を求める。 成功する開始位置と向きの全組。

## API

`eez::daily::zero_bounce_clear_starts(p)`

direction は −1 または +1。負値は std::nullopt。N≤INT_MAX。

**計算量：** $O(N)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ZeroBounceClearStarts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,2};
    auto a=zero_bounce_clear_starts(p);
    assert(a && a->size()==1 && a->front().direction==1);
}
~~~

## 成立する理由

開始地点の左右にはそれぞれ残っている石の総量 L,R がある。一回反射するごとに選ばれた側が一個減り、次は反対側に当たる。正の山を越えるには先にその山を空にするため、同じ側の途中で石を飛ばして退出することはない。左右の総量が同じなら両向き、1 違うなら多い方へ向く場合だけ成功する。
