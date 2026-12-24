---
title: 残量を負にせず左右へ一マスずつ領域を広げる
documentation_of: ../../daily/algorithm/SeededEnergyExpansion.hpp
---

種点と左右の符号付きエネルギーが与えられる。現在領域に隣接した一要素を吸収し、指定区間全体を得る。 吸収する元添字の列。

## API

`eez::daily::seeded_energy_expansion(p,seed,left,right,initial,cell_budget)`

目標は [left,right)、端までしか吸収しない。種点は初めから含まれ、その値は残量に加えない。各吸収後の残量は非負。不能・不正は `std::nullopt`。既定 800 万セル、長さ INT_MAX 以下。予算超過は `std::length_error`。

**計算量：** 左・右の個数 $L,R$ として $O((L+1)(R+1))$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/SeededEnergyExpansion.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-3,0,4,-1};
    auto a=seeded_energy_expansion(p,1,0,4,0);
    assert(a && a->front()==2 && a->size()==3);
}
~~~

## 成立する理由

左右から何個ずつ取ったかで領域とエネルギー残量は一意。左右それぞれの累積和からその残量を計算し、直前のどちらか一方の状態から到達できる非負状態だけを残す。最後に前駆方向を逆に読む。
