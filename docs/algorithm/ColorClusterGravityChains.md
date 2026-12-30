---
title: 同値四連結成分のサイズ閾値付き同時削除・列圧縮
documentation_of: ../../daily/algorithm/ColorClusterGravityChains.hpp
---

色と空白からなる盤で、指定個数以上の同色四連結成分を全て同時に消し、各列を落下させる。消去を伴う回数および静止盤を求める。

## API

`color_cluster_gravity_chains(board, threshold)` は `{rounds, board}`。空白は .。初期に空きがあっても最初の判定前には落下させない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ColorClusterGravityChains.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto [n,b]=color_cluster_gravity_chains({"A.","AA"},3); assert(n==1 && b[1]=="..");
}
~~~
{% endraw %}

## 正当性

各回の成分判定を同じ盤で行い、全ての除去を確定した後に列順を保って下詰めする。これは同時消去と落下の規則そのもので、消去がなければ固定点である。

## 計算量・制約

連鎖回数 $R$、盤面積 $S$ とすると時間 $O((R+1)S)$、空間 $O(S)$。
