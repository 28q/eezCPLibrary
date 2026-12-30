---
title: 木の辺を付け替えてパスグラフにする最少操作数
documentation_of: ../../daily/algorithm/MinimumTreeToLineRewires.hpp
---

## 問題

木から辺を 1 本外して別の辺を張り、各手の後も木を保つ。一本の道にする最少手順を求める。

## API

`minimum_tree_to_line_rewires(parent)` は `RewireToLine{old_u,old_v,new_u,new_v}` の列を返す。辺が不要なときは空列。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

最終路に残す元辺は各頂点次数が 2 以下の森。親辺を残すかで二状態に分け、子辺を残す利得が正のものから空いている次数だけ選べば最大本数になる。残った各パスを縮約した木を根側から訪ね、未訪問の枝への旧接続を一つ外して、それまでの列の末尾にそのパスをつなぎ直す。常に切断先の外から結ぶので木のままで、消した本数と同じ回数で列が完成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumTreeToLineRewires.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto ops=minimum_tree_to_line_rewires({-1,0,0,0});
    assert(ops.size()==1);
}
~~~
{% endraw %}
