---
title: 他製品が安さと機能包含の両方で勝る例を検出する
documentation_of: ../../daily/algorithm/StrictFeatureDominance.hpp
---

各製品は価格と機能集合を持つ。代替品が同額以下で元の全機能を持ち、さらに安いか機能が真に多いときに厳密優越とする。 厳密優越される製品と、それを優越する代替品の添字を一例返す。

## API

`strict_feature_dominance(products)`。機能番号は32ビット、同一製品内の重複機能は一つにまとめる。全条件同じ二製品は厳密優越にならない。

~~~cpp
#include "daily/algorithm/StrictFeatureDominance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<FeaturePricedProduct>p{ {10,{1,1}},{10,{2,1}} }; auto z=strict_feature_dominance(p); assert(z && z->first==0 && z->second==1);
}
~~~

## 正当性と計算量

価格・機能数で候補を絞り、ソートした機能リストを二本のポインタで包含判定する。集合の真包含は、包含して項数が異なることと同値。

製品数 $N$、一製品の最大記載数 $F$ として時間 $O(NF\log F+N^2(F+1))$、空間 $O(N(F+1))$。
