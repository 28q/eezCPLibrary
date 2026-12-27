---
title: 上限以下の共通 XOR 値で総和を最大化する
documentation_of: ../../daily/algorithm/UpperBoundedXorSumChoice.hpp
---

非負整数列の全要素に同じ整数 $X$ を XOR する。$0\le X\le K$ の範囲で変換後の総和を最大にする $X$ と最大値を求める。

## API

`eez::daily::upper_bounded_xor_sum_choice(values,k)`

最適な $X$ が複数なら最小のものを返す。 値・上限は uint64_t、最適な和が uint64_t に入らないとき overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 64 bit 幅 $W$ として $O(W(N+1))$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/UpperBoundedXorSumChoice.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=upper_bounded_xor_sum_choice({1,6,3},7); assert(q.sum==14 && q.x==4);
}
~~~

## 成立する理由

各ビットを立てる利得はそのビットで 0 の要素数、立てない利得は 1 の要素数で決まる。上位から上限と一致中・既に小さいの二状態で最大値と最小の引数を更新する。

**関連問題：** [ABC117D](https://atcoder.jp/contests/abc117/tasks/abc117_d)
