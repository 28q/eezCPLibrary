---
title: 二色の品を使い切って、色ごとの個数の組がすべて異なる非空束を最大数作る
documentation_of: ../../daily/algorithm/DistinctTwoResourceBundles.hpp
---

同じ色どうしは区別しない赤品 $R$ 個と青品 $B$ 個がある。各束に少なくとも一品入れ、どの二束も赤・青の個数の組が一致しないようにする。 作れる束数の最大値を返す。指定上限までの複数質問を一度の前計算で扱う。

## API

`DistinctTwoResourceBundles(max_red,max_blue)` を作り `max_groups(r,b)` で問い合わせる。両上限は0..500。両方0なら0。

~~~cpp
#include "daily/algorithm/DistinctTwoResourceBundles.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    DistinctTwoResourceBundles f(3,3); assert(f.max_groups(2,2)==3 && f.max_groups(0,3)==2);
}
~~~

## 正当性と計算量

赤個数 $x$ が同じ束が $t$ 個あるとき、最小青合計は $0+\cdots+(t-1)$（$x=0$ は $1+\cdots+t$）。使う正の赤個数を小さい順に1,2,…へ圧縮できるため、試す最大 $x$ は $x(x+1)/2\le R$ まで。各 $x$ ごとに二次元容量DPを一回更新する。残量がある場合は辞書順最大の既存束に全部足しても別の束と一致せず、容量以下から全量使用へ移せる。

 $U=R+1,V=B+1$ として前処理時間 $O(UV\sqrt{UV})$、空間 $O(UV)$、質問 $O(1)$。
