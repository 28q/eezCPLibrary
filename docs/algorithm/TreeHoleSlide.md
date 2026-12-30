---
title: 木上の一空頂点との隣接交換による配置変換
documentation_of: ../../daily/algorithm/TreeHoleSlide.hpp
---

## 問題

木上の配置 $P,Q$ はそれぞれ空きマスを1個持つ。空きマスと隣の駒を交換して $Q$ にできるかを求める。

## API

`tree_hole_slide(parent,p,q)` は可能なら最短経路（空きマスが通る頂点列）を返す。

ラベルは int、空きマスを −1 とする。他の値は重複してよい。戻り値は optional<vector<int>>。経路の先頭は初期空所。操作回数は頂点数から1を引く。

親配列は0始まりで、根だけ `-1` とする。空の木、閉路、範囲外の親は `invalid_argument`。

## 計算量

$N$ は頂点数。 時間 $O(N)$、補助領域 $O(N)$。

## なぜ正しいか

木の歩道から直前の辺を戻る往復を削っても配置は変わらない。残るのは始点と終点の間の唯一の単純路なので、その通りに交換した結果と目標を比較すれば必要十分。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeHoleSlide.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> parent{-1,0,1}, p{-1,4,5}, q{4,5,-1};
    auto path=tree_hole_slide(parent,p,q);
    assert(path && *path==std::vector<int>({0,1,2}));
}
~~~
{% endraw %}
