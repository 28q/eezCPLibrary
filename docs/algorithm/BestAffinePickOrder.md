---
title: 指定個数の一次関数を並べて合成値を最大化する
documentation_of: ../../daily/algorithm/BestAffinePickOrder.hpp
---

整数係数の関数 $f_i(x)=a_i x+b_i$ から異なる $K$ 個を選び、好きな順に初期値 1 に適用する。得られる最大値を求める。

## API

`eez::daily::best_affine_pick_order(functions,k)`

最大値。選ぶ個数が候補数を超える場合は nullopt、真の答えが int64_t に収まらなければ overflow_error。 各関数は $a_i\ge1,b_i\ge0$ を満たす int の組。恒等写像・平行移動も扱う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N+NK)$ 時間、入力の並べ替え込み $O(N+K)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BestAffinePickOrder.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(best_affine_pick_order({ {2,0},{1,5},{3,0} },2)==18);
}
~~~

## 成立する理由

隣接二関数のどちらを先に適用すると得かは、初期値によらず $(a_j-1)b_i$ と $(a_i-1)b_j$ の比較で決まる。恒等写像を別扱いしてこの順に整列し、個数ごとの最大値を DP する。

**関連問題：** [ABC366F](https://atcoder.jp/contests/abc366/tasks/abc366_f)
