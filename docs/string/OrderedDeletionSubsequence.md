---
title: 指定順に消して部分列が残る最終時点を求める
documentation_of: ../../daily/string/OrderedDeletionSubsequence.hpp
---

## 問題

$P$ の互いに異なる位置を指定順に消す。$Q$ が残った列の部分列になる最大削除数を求める。

## API

`ordered_deletion_subsequence(P,Q,order)`（名前空間 `eez::daily`）。`order` は 0 始まりの元添字の `span<const size_t>`。`cuts` は使った先頭の要素数、`kept` は $Q$ の埋め込み。重複・範囲外または初めから部分列でない場合は `nullopt`。

## 判定と計算量

各位置に消される時刻を書けば、時刻を固定したとき左からの貪欲走査で部分列判定できる。時刻を進めて失った埋め込みは復活しないので、境界を二分探索し、最後に実際の位置を回収する。

$N=\lvert P\rvert, M=\lvert Q\rvert$。$R$ を指定位置数として時間 $O(N\log(R+2)+R)$、領域 $O(N+M)$。

## 使用例

~~~cpp
#include "daily/string/OrderedDeletionSubsequence.hpp"
#include <array>
#include <cassert>
int main() {
    std::array<std::size_t,3> order{3,1,0};
    auto w=eez::daily::ordered_deletion_subsequence("abcacb","ab",order);
    assert(w && w->cuts==2 && w->kept[0]==0);
}
~~~
