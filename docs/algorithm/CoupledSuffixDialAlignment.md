---
title: 接尾辞 +1 と一点 −1 の mod 10 操作による列変換の最小回数
documentation_of: ../../daily/algorithm/CoupledSuffixDialAlignment.hpp
---

各要素が0,…,9 の列に対し、接尾辞全体に1加えるか一点だけ1減らす（法10）操作で目標列へ一致させる最小回数を求める。

## API

`eez::daily::coupled_suffix_dial_alignment(a, target)`

最小回転数と位置順の符号付き回転。正なら接尾辞加算、負なら一点減算。 双方の長さは同じで、各成分は 0 以上 9 以下。条件外は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 十進を固定し時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/CoupledSuffixDialAlignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=coupled_suffix_dial_alignment({3,2,6},{4,4,6}); assert(p.cost==4);
}
~~~

## 成立する理由

前方で確定した接尾辞回転の合計を 10 で割った余りだけを状態に持つ。同じ位置で両方向へ回す一対は、後続位置での接尾辞加算一回と同じ効果で割高なので不要。よって現在の数字を合わせる二方向の最短回転を比較すれば足りる。

**関連問題：** [BOJ2494](https://www.acmicpc.net/problem/2494)
