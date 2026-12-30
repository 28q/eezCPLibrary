---
title: 格子外遷移が発生した位置を保存する複数移動命令の実行
documentation_of: ../../daily/algorithm/EdgeWarningExplorers.hpp
---

有限長方形格子上で各駒の開始位置・向き・左右回転/前進列を順に与える。境界から落ちた駒は消え、その地点からの以降の盤外前進は方向によらず無効になる。各駒の最終位置と落下を求める。

## API

`edge_warning_explorers(h,w,programs)`。行は下向き。向きは北東南西の0..3。L/R/Fのみ。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EdgeWarningExplorers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<EdgeExplorer> a; a.push_back({{0,0},0,"F"}); a.push_back({{0,0},3,"F"}); auto z=edge_warning_explorers(1,1,a); assert(z[0].lost && !z[1].lost);
}
~~~
{% endraw %}

## 正当性

落下の影響は「そのセルに以前の落下印があるか」だけで決まる。命令順で集合に追加し、駒が落ちた後の残り命令は処理しない。

## 計算量・制約

命令総数 $L$、駒数 $K$。ハッシュ集合を用い期待時間 $O(L+K)$、追加空間 $O(K)$。
