---
title: 指定サイズの分割で各組の最大値と最小値の和を最大化
documentation_of: ../../daily/algorithm/GiftExtremaAllocation.hpp
---

各組の正の要素数が指定される。全要素を分割し、各組の最小値と最大値の和を評価値とする（1 要素ならその 2 倍）。 評価値の総和が最大となる添字分割を返す。

## API

`allocate_gift_extrema(values,counts)` は元の受取人順の品添字リスト。不正な個数・総数不一致は `invalid_argument`。非負32ビット値、同額の割当は任意。

~~~cpp
#include "daily/algorithm/GiftExtremaAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> v{1,2,7,9}, c{1,3};
    auto a=allocate_gift_extrema(v,c);
    assert(v[a[0][0]]==9 && a[1].size()==3);
}
~~~

## 正当性と計算量

最大値の枠には上位 $K$ 品を置いてよい。1 品だけの人は同じ値を 2 回加えるため、それらに最上位品を渡す。残り各人には最大品に加えて受取数から 1 を引いた個数の品が要る。余りを価値昇順に並べ、大人数の人から連続ブロックを取る。同じ開始点で長短のブロックを入れ替えると、長い方を先にしたとき次のブロックの最小値は下がらない。任意の割当も最小値順でブロックに詰め直せば各最小値を下げずに済む。

品数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
