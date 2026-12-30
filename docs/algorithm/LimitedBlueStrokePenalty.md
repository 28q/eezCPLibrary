---
title: 二値列への区間代入1を高々 K 回行う最大不一致重みの最小化
documentation_of: ../../daily/algorithm/LimitedBlueStrokePenalty.hpp
---

初期値0の列に対し、区間の全点を1にする操作を高々 K 回行う。目標二値列と異なる位置に指定の罰則重みがあるとき、その最大値を最小化する。

## API

`eez::daily::limited_blue_stroke_penalty(target,penalty,k)`

最小の最大罰と、塗る半開区間の列。 目標色は0が赤・1が青、罰は非負。すべて一致するか誤りが零罰だけなら値零。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log(V+2))$ 時間、出力以外は $O(1)$ 空間（$V$ は最大罰）。

## 使用例

~~~cpp
#include "daily/algorithm/LimitedBlueStrokePenalty.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=limited_blue_stroke_penalty({1,0,1},{7,2,9},1); assert(p.penalty==2 && p.strokes.size()==1);
}
~~~

## 成立する理由

罰の候補 $t$ を決めれば、それより高い罰の点だけ指定色を守ればよい。必須赤をまたぐ一筆は不可で、赤の間の必須青は一筆でまとめて塗れる。必要筆数が単調なので二分する。

**関連問題：** [CF2070C](https://codeforces.com/contest/2070/problem/C)
