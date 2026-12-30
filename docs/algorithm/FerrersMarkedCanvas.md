---
title: 指定 0/1 セルを満たす左上閉包行列の構成
documentation_of: ../../daily/algorithm/FerrersMarkedCanvas.hpp
---

黒いセルの左上にある全セルも黒でなければならない。巨大な盤で指定された黒と白を保つ塗り方が存在するか判定し、最小の黒領域を圧縮して返す。

## API

`ferrers_marked_canvas(h,w,black,white)`。結果の各 `{last_row,width}` は、前段の直後からその行（含む）まで左端 width セルを黒とする。最後の段より下は白。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FerrersMarkedCanvas.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=ferrers_marked_canvas(100,100,{{2,7},{8,3}},{{5,4}});
    assert(a&&a->size()==2&&a->back().width==4);
}
~~~
{% endraw %}

## 正当性

各黒指定セルで右下を定める長方形の和集合が、必要な最小の黒集合。下から上へ行を走査し、これまでに見た黒セルの最大列を保つ。同じ行の黒も取り込んだ後、この境界内に白指定があればどの塗り方でも矛盾する。

## 計算量・制約

指定数 $M$ に対し時間 $O(M\log M)$、領域 $O(M)$。縦横は正の int、盤面積分のメモリ不要。
