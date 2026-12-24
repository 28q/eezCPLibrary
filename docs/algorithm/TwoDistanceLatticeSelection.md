---
title: 二種類の平方距離を避ける格子点選択
documentation_of: ../../daily/algorithm/TwoDistanceLatticeSelection.hpp
---

$2N\times 2N$ の格子点から、選んだどの二点間の距離の二乗も $D_1,D_2$ のいずれにもならないように $N^2$ 点を選ぶ。

## API

`two_distance_lattice_selection(n,d1,d2)`（名前空間 `eez::daily::board`）

$N$ と二つの二乗距離は正。距離は `uint64_t`。点には重複がなく、距離は普通のユークリッド距離の二乗。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoDistanceLatticeSelection.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto v=two_distance_lattice_selection(2,1,2); assert(v.size()==4);
}
~~~
{% endraw %}

## 判定の根拠

$D$ が4の倍数なら実現する差の両座標は偶数で、4を取り除くごとに一段縮める。残りが奇数なら座標和の偶奇、2 modulo 4 なら一方の座標の偶奇が必ず異なる。同じ二色の組に属する点は両方の距離を避ける。鳩の巣原理で十分な組がある。

## 計算量と契約

時間 $O(N^2+\log D_1+\log D_2)$、返値を除く追加領域 $O(1)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
