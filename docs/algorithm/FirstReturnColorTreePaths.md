---
title: 同値端点ラベルが内部で現れない木の単純路数
documentation_of: ../../daily/algorithm/FirstReturnColorTreePaths.hpp
---

## 問題

色付きの木に対し、両端の色が一致し、その色が内部に現れない単純路の本数を求める。

## API

`first_return_color_tree_paths(parent, color)`。`parent` は根を `-1` とする親配列。色は任意の `int`。

## 計算量

時間 $O(N\log^2 N)$、空間 $O(N)$。

## なぜ正しいか

各部分木からその根を見たとき、途中に同色のない頂点数を色別に保つ。根と同色の子孫は根と組み合わせてから隠す。残る色は異なる子から一つずつ取った積だけ増える。各道を最浅共通祖先で一度だけ数える。併合では小さい辞書を移す。重複キーが半分以上ならその消滅に、それ以外なら辞書の定数倍率の成長に反復を課金できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FirstReturnColorTreePaths.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(first_return_color_tree_paths({-1,0,1,1},{1,2,1,1})==3);
}
~~~
{% endraw %}
