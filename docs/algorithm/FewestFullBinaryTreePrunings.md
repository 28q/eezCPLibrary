---
title: 根を選び各頂点の子の個数を0か2にする木の最少頂点削除
documentation_of: ../../daily/algorithm/FewestFullBinaryTreePrunings.hpp
---

## 問題

無向木から頂点を取り除き、残る木の根を選び直す。全ての頂点の子が 0 または 2 個となるための最少削除と残す頂点を求める。

## API

`fewest_full_binary_tree_prunings(parent)` は `{removed, root, kept}`。入力の根は表現のためだけに使い、計画の根は全頂点から選ぶ。「全ての段が埋まる」制約ではなく、各頂点の子が 0 または 2。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

ある隣接方向を親に固定した頂点は、葉として 1 個だけ残すか、他の方向から最良の二枝を取るか。全方位 DP で各有向辺の最大保存数を計算する。上位 3 本を持てば、一つ除外した二枝も定数時間で選べる。全ての根を比較して同じ選択を復元する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FewestFullBinaryTreePrunings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=fewest_full_binary_tree_prunings({-1,0,0,0});
    assert(p.removed==1 && p.kept.size()==3);
}
~~~
{% endraw %}
