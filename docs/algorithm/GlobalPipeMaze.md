---
title: 全頂点の方向属性の一斉回転付き格子最短路
documentation_of: ../../daily/algorithm/GlobalPipeMaze.hpp
---

通路の口が描かれた各マスを上下左右に進むか、全マスの口を一斉に時計回りに90度回せる。始点から終点までの最少操作列を求める。

## API

`global_pipe_maze(P,start,goal)`（名前空間 `eez::daily::board`）

`+ - |` は十字・横・縦、`^ > v <` は一口、`U R D L` はその向きだけ閉じる三口、`*` は閉鎖。移動は両端とも口が通じる時だけ。`C` は回転、`URDL` は移動。`nullopt` は不可能。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/GlobalPipeMaze.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto s=global_pipe_maze({"||"},{0,0},{0,1}); assert(s && *s=="CR");
}
~~~
{% endraw %}

## 判定の根拠

回転位相は4通り。位置・位相を頂点にすれば、回転も移動も重み1の辺になる。元の向きへ逆回転して二つの口が向き合うことを確認する。

## 計算量と契約

時間・領域 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
