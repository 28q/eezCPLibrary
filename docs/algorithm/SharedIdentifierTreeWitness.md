---
title: 共通ラベル集合による接続グラフの全域木
documentation_of: ../../daily/algorithm/SharedIdentifierTreeWitness.hpp
---

## 問題

各地点に公開された所属番号の集合がある。共通番号を持つ地点間だけを結び、全域木の各辺と、その接続の証拠となる番号を構成する。

## API

`build(labels)`。各頂点の公開番号列（同じ番号の重複可）から、`Edge{u,v,label}` の全域木を返す。同じ番号が両端の入力に存在する。非連結は `nullopt`。0、1 頂点は空列。

## 計算量

番号の延べ数 $S$、異なる番号数 $L$。時間 $O(N+S(\log(L+2)+\alpha(N)))$、空間 $O(N+L)$。

## なぜ正しいか

各番号を持つ頂点を、その番号を最初に見た頂点を中心とした星で結ぶと、同じ番号で作る完全グラフと連結性が同じになる。異なる成分を初めて結ぶ辺だけ採用するので、連結なら番号付きの全域木が得られる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SharedIdentifierTreeWitness.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using W=SharedIdentifierTreeWitness;
    auto a=W::build({{3,9},{9,11},{11,8}});
    assert(a && a->size()==2 && a->front().label==9);
}
~~~
{% endraw %}
