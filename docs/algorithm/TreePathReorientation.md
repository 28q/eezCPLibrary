---
title: 有向木のパス全辺反転による辺向き変換
documentation_of: ../../daily/algorithm/TreePathReorientation.hpp
---

## 問題

同じ木の2通りの辺の向き $P,Q$ が与えられる。現在の向きに沿う単純路を選び、全辺を一度に反転させて $Q$ を作る最小回数を求める。

## API

`tree_path_reorient(parent,before,after)` は最小本数の有向路と各頂点列を返す。

根以外の v で 1 は v→parent[v]、0 は逆。根の成分は0/1の任意値で結果に影響しない。辺の向きがもとから一致する場合は空の vector<vector<int>> を返す。

親配列は0始まりで、根だけ `-1` とする。空の木、閉路、範囲外の親は `invalid_argument`。

## 計算量

$N$ は頂点数。 時間 $O(N)$、補助領域 $O(N)$。

## なぜ正しいか

向きの違う辺のみを初期方向に取る。この有向森の各頂点で入辺と出辺を対にすると、有向路に分解できる。反転1回では両端の出次数だけが各1変わるので、正の出次数超過の総和より少ない路にはできない。構成はこの下界と一致する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreePathReorientation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> parent{-1,0,1}, before{0,0,0}, after{0,1,1};
    auto paths=tree_path_reorient(parent,before,after);
    assert(paths.size()==1 && paths.front()==std::vector<int>({0,1,2}));
}
~~~
{% endraw %}
