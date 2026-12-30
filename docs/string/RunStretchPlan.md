---
title: 最小同字連続長制約付き文字複製による列変換
documentation_of: ../../daily/string/RunStretchPlan.hpp
---

## 問題

同じ文字が連続する部分の長さが $T$ 以上なら、その中の 1 文字を隣にもう 1 個複製できる。文字列 $P$ を $Q$ に変えられるかを判定する。

## API

`run_stretch_plan(P,Q,T=2)`（名前空間 `eez::daily`）。`RunStretch{original_index,copies}` の列。同じラン内のどの文字を複製してもよく、添字は操作前の $P$ 上の位置。$T=0,1$ も許す。

## 判定と計算量

操作はランの文字・順序を変えない。対応する元の長さ $a$ と目標 $b$ について、$a=b$ または $T\le a<b$ が各ランで必要十分。一回で長さは 1 しか増えないので、複製数の合計はそのまま最少手数になる。

$N=\lvert P\rvert, M=\lvert Q\rvert$。時間 $O(N+M)$、出力を除く補助領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/string/RunStretchPlan.hpp"
#include <array>
#include <cassert>
int main() {
    auto w=eez::daily::run_stretch_plan("abb","abbbb");
    assert(w && w->size()==1 && w->at(0).copies==2);
}
~~~
