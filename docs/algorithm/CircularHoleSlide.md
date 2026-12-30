---
title: 円環上の空所との隣接交換による最少配置変換
documentation_of: ../../daily/algorithm/CircularHoleSlide.hpp
---

## 問題

円環上の2配置 $P,Q$ がそれぞれ唯一の空所を持つ。空所を左右どちらかの隣の駒と交換して $Q$ にする最少回数を求める。

## API

`circular_hole_slide(p,q)` は最少回数の符号付き移動量（正は時計回り・負は逆）を返す。

空所は −1、他の int ラベルは重複可。空でない同長列が必要。成功時は返された符号の方向へ空所を絶対値回滑らせるだけでよい。同数のときの方向は未規定。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

直後に逆走する2手は相殺できるので最短手順は一方向。空所は1手ごとに1マス進み、空所の直後から読んだ残りのラベル列は1つ回転する。KMPで有効な全シフトを見つける。円環を1周したとき空所は同じ位置に戻り、駒列はさらに1つシフトすることを用いて、各方向の最少回数を直接求める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CircularHoleSlide.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,7,9}, q{7,-1,9};
    auto d=circular_hole_slide(p,q);assert(d && *d==1);
}
~~~
{% endraw %}
