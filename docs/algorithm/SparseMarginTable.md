---
title: 行和と列和を満たす疎な非負整数表を構成する
documentation_of: ../../daily/algorithm/SparseMarginTable.hpp
---

各行・各列の目標和が与えられる。それらと一致する非負整数行列を、非零セルの列として構成する。

## API

`sparse_margin_table(rows,cols)` は `optional<vector<MarginEntry>>`。各要素 `{row,col,value}`。入力・値は uint64_t。総和を64ビットに制限しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SparseMarginTable.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=sparse_margin_table({3,0,2},{1,4});
    assert(z && z->size()==3);
}
~~~
{% endraw %}

## 正当性

未処理の先頭行と先頭列に残る量の最小値を割り当てると、どちらかの残量が0になり、その行か列を捨てられる。総和一致なら両側が必ず尽き、不一致なら片側に正の残量が残る。

## 計算量・制約

行数 $H$、列数 $W$ として時間・領域 $O(H+W)$。非零個数は非空の場合でも高々 $H+W-1$。
