---
title: 同じ大きさの全ての窓を完全一致で分類する
documentation_of: ../../daily/algorithm/ExactPatchClassGrid.hpp
---

文字盤上の固定サイズの長方形窓を全て切り出し、内容が等しい窓だけに同じ番号を付ける。異なるパターン数と窓の位置別番号を求める。

## API

`exact_patch_class_grid(board,ph,pw)`。窓は正の大きさ、置けなければ0と空盤。一つの指定パターンの検索ではなく、全ての窓を同時に分類する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExactPatchClassGrid.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto [k,id]=exact_patch_class_grid({"aba","aba"},2,1); assert(k==2 && id[0][0]==id[0][2]);
}
~~~
{% endraw %}

## 正当性

短いブロックでの完全一致番号の二つ組を新しい番号にして長さを倍増する。2の冪でない長さは両端の最大2冪長ブロックの和集合が窓全体を覆う。横で完成した番号を縦方向に同様に処理すれば、乱択ハッシュを使わず完全一致を決定できる。

## 計算量・制約

$S=HW$ として時間 $O(S\log(S+2)(1+\log(p_h p_w)))$、空間 $O(S)$。
