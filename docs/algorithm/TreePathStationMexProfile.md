---
title: 木の単純路の頂点ラベル MEX 分布
documentation_of: ../../daily/algorithm/TreePathStationMexProfile.hpp
---

## 問題

0 から連続した番号を持つ木の駅間で、旅程中に現れない最小の駅番号ごとに、相異なる二駅の順序なし対の個数を求める。

## API

`TreePathStationMexProfile::solve(n, edges)`。頂点番号は $0,\ldots,N-1$。長さ $N+1$ の配列で駅対を重複なく数える。一駅だけの木では全て 0。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

$0,\ldots,k-1$ を全部通る駅対数を $F_k$ とすると、答えは $F_k-F_{k+1}$。0 を根にすると、必須駅は高々二つの異なる根の枝に分かれ、その各枝で一つの祖先鎖に乗る必要がある。DFS 区間で鎖を延長できるかを判定する。二枝なら端点側の部分木サイズの積、一枝ならその最深点の部分木サイズとその根分岐の外の駅数の積になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreePathStationMexProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,1},{1,2}};
    assert((TreePathStationMexProfile::solve(3,e)==std::vector<std::uint64_t>{1,0,1,1}));
}
~~~
{% endraw %}
