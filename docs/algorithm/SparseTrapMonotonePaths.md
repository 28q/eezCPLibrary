---
title: 大きな盤で列挙された少数の罠を踏まない右下経路数
documentation_of: ../../daily/algorithm/SparseTrapMonotonePaths.hpp
---

縦横が大きく罠の座標だけが少数与えられる盤で、左上から右下へ右・下移動を行う。どの罠にも着地しない経路の個数を法10^9+7で求める。

## API

`sparse_trap_monotone_paths(h,w,traps)`。添字0始まり。重複罠を許し、開始・終了が罠なら0。H+W−2 は法未満。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SparseTrapMonotonePaths.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(sparse_trap_monotone_paths(3,3,{{1,1}})==2);
}
~~~
{% endraw %}

## 正当性

行・列順に罠と終点を並べる。各点への全単調路から、先に踏んだ最初の罠を経由する経路数を引く。罠の座標の半順序に従い、手前の罠まで他に踏まない数とその後の制約なし二項係数を掛ければ各不適格経路が一度だけ除かれる。

## 計算量・制約

罠 $P$ 個として時間 $O(H+W+P^2+\log p)$、領域 $O(H+W+P)$（$p=10^9+7$）。
