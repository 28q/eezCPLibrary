---
title: 長方形を反転して白い単調路を作る最少回数
documentation_of: ../../daily/algorithm/WhiteMonotoneRectangleRoute.hpp
---

二値盤の長方形を任意に選び全セルを反転する。左上から右下まで白マスだけを右・下に進めるようにする最少操作列を求める。

## API

`white_monotone_rectangle_route(P)`（名前空間 `eez::daily::board`）

`'1'` が黒。両辺正。`path` は両端を含む経路、`flips` の `first,last` は反転矩形の左上・右下（両端を含む）。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/WhiteMonotoneRectangleRoute.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=white_monotone_rectangle_route({"011","010","110"}); assert(p.flips.size()==1);
}
~~~
{% endraw %}

## 判定の根拠

固定した単調路と矩形の共通部分は連続区間。黒の連が $k$ 個なら両端を白で延長した境界は $2k$ 箇所で、一回の反転は二境界しか変えられない。各黒連の端点の矩形を反転すれば等号達成。黒連数を最小化する経路をDPする。

## 計算量と契約

時間・領域 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
