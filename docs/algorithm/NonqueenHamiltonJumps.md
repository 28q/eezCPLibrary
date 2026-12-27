---
title: 同じ行・列・対角線を避けるジャンプで全マスを一度ずつ巡る
documentation_of: ../../daily/algorithm/NonqueenHamiltonJumps.hpp
---

毎回、直前と同じ行・列・斜め線上にないマスへ跳ぶ。H×W個の全マスを一度ずつ訪れる順序を構成する。

## API

`nonqueen_hamilton_jumps(h,w)`。公式範囲の両辺20以下と1マス辺に対応する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NonqueenHamiltonJumps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=nonqueen_hamilton_jumps(2,5); assert(p && p->size()==10); assert(!nonqueen_hamilton_jumps(3,3));
}
~~~
{% endraw %}

## 正当性

H≤W にそろえ、各ブロックで行 i を順に、列 (jt+iq) mod W を通る。gcd(t,W)=1 なら被覆は一意。ブロック内は q≠0,±1、境界は t−(H−1)q≠0,±(H−1) mod W とすれば禁止線を避ける。小さな公式範囲の係数対を全検査し、唯一別構成が要る4×4には確認済みの経路を使う。1行は1マスに限る。2×2から2×4では許容辺が不連結、3×3では中央が孤立する。

## 計算量・制約

時間 $O(W^2\log W+HW)$、返値を除く空間 $O(1)$（$H\le W$ に交換後）。
