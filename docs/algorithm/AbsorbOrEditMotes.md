---
title: 現在値より小さい正整数の加算と挿入・削除による全要素消去
documentation_of: ../../daily/algorithm/AbsorbOrEditMotes.hpp
---

初期値が正整数で与えられる。現在値未満の要素を無料で取り除き、その値を現在値に加えられる。正整数の追加と既存要素の削除の費用は各 1。 元の全要素を加算による除去または単純削除する最小費用を求める。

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
