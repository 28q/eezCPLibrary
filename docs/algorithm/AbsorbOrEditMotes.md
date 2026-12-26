---
title: 小さい粒を吸収し、全粒を処理する最小編集回数を求める
documentation_of: ../../daily/algorithm/AbsorbOrEditMotes.hpp
---

初期の正の大きさが与えられる。それより厳密に小さい粒は無料で吸収して自分に加えられる。正の大きさの新粒追加と既存粒削除は 1 回 1 費用。 既存粒をすべて吸収または削除するための最少費用を求める。

## API

`mote_edit_count(initial,motes)` は最少費用。大きさは正の32ビット。

~~~cpp
#include "daily/algorithm/AbsorbOrEditMotes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,1,1,6}; assert(mote_edit_count(2,a)==1);
}
~~~

## 正当性と計算量

小さい順に吸収して不利にならない。追加して吸うなら、今吸える最大の $s-1$ が最善。ある大きさの粒を消し後でより大きい粒を吸う解では、削除をその後まで遅らせ、最初の粒も一緒に無料で吸える。従って全削除を残りの接尾辞にまとめてよい。各接尾辞を削除した場合と、最大追加を繰り返す場合を比較する。初期 1 はどんな粒も無料で吸えない。

時間 $O(N\log N+\log(V+2))$、空間 $O(N)$。$V$ は最大粒サイズ。追加のたびに $s-1$ が倍増する。
