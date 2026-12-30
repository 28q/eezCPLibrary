---
title: 全体和が正かつ全 a×b 部分矩形和が負の整数行列構成
documentation_of: ../../daily/algorithm/NegativeWindowPositiveTotal.hpp
---

$H\times W$ の整数盤で、全体和を正、すべての連続 $a\times b$ 領域の和を負にする値の配置を求める。

## API

`negative_window_positive_total(h,w,a,b)`（名前空間 `eez::daily::board`）

各寸法は正で窓は盤に収まること。`nullopt` は数学的に不可能。構成された値は符号付き64ビット。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NegativeWindowPositiveTotal.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=negative_window_positive_total(1,3,1,2); assert(r && (*r)[0][0]+(*r)[0][1]<0);
}
~~~
{% endraw %}

## 判定の根拠

両辺が対応する窓長で割り切れるなら分割して足すと矛盾。割り切れない辺の長さを $L$、窓長を $p$ とする。各周期の最終点を $-(p-1)A-1$、他を $A=\lfloor L/p\rfloor+1$ とすればどの周期和も $-1$、余りは全て正で全体和は正。

## 計算量と契約

不可能なら $O(1)$、可能なら時間・返値領域 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
