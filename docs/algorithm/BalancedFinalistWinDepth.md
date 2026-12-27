---
title: 対戦前の勝数差が高々一の勝ち抜き大会で、優勝者の最多試合数を求める
documentation_of: ../../daily/algorithm/BalancedFinalistWinDepth.hpp
---

一敗脱落の大会に $N$ 人が参加する。各試合の直前、二人の既勝数の差は1以下でなければならない。 組み合わせと勝者を任意に選んだときの優勝者の最大勝数を返す。

## API

`balanced_finalist_win_depth(n)`。人数は正の64ビット整数。一人なら0。

~~~cpp
#include "daily/algorithm/BalancedFinalistWinDepth.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(balanced_finalist_win_depth(10)==4);
}
~~~

## 正当性と計算量

優勝者が $h$ 勝するのに必要な最少人数は $L_0=1,L_1=2,L_h=L_{h-1}+L_{h-2}$。最後の対戦前の相手も少なくとも $h-2$ 勝が必要だからである。高さを揃えた組合せでは葉数 $L_h$ から $2^h$ まで全て可能：子の高さを $(h-1,h-2)$ か $(h-1,h-1)$ とした二つの和区間が隣接または重なる。従って最大の $h$ は $L_h\le N$ で決まる。

時間 $O(\log N)$、空間 $O(1)$。
