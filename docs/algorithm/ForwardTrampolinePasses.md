---
title: 現在値を歩幅として右移動し単位減算する最小走査回数
documentation_of: ../../daily/algorithm/ForwardTrampolinePasses.hpp
---

正の整数列の任意の位置から走査を開始する。現在値 $s$ だけ右へ跳び、踏んだ点の値は $\max(1,s-1)$ にする。列外で一走査を終える。全点を 1 にする最少走査数を求める。

## API

`eez::daily::forward_trampoline_passes(a)`

最少走査数と各位置から追加で開始する回数。 各点の値は正。0 以下は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/ForwardTrampolinePasses.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=forward_trampoline_passes({3,1,2}); assert(p.passes==2);
}
~~~

## 成立する理由

位置 $i$ には最低 $a_i-1$ 回の訪問が必要。不足分をここから開始し、過剰分は幅 1 で次へ送る。最初の $a_i-1$ 回の着地点は $i+2$ から $i+a_i$ へ一回ずつなので差分配列に記録できる。余分な開始をより左に置いても、処理済みの幅 1 の点を通ってここへ来るだけで必要回数を節約できない。

**関連問題：** [CF1491C](https://codeforces.com/problemset/problem/1491/C)
