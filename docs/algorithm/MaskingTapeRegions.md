---
title: 長方形集合で覆われていない格子の四連結成分面積
documentation_of: ../../daily/algorithm/MaskingTapeRegions.hpp
---

幅・高さが既知の盤に重なりを許す軸平行の長方形テープを載せる。覆われていない単位マスを辺で連結する成分の個数と面積を求める。

## API

`masking_tape_regions(w,h,rects)`。矩形は {x1,y1,x2,y2} の半開区間。板の内部に含む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MaskingTapeRegions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=masking_tape_regions(5,3,{{2,0,3,3}}); assert((a==std::vector<std::int64_t>{6,6}));
}
~~~
{% endraw %}

## 正当性

全ての矩形境界で座標圧縮すれば、各圧縮セル内の被覆有無は一定で、正の長さの辺を共有する隣接関係も保たれる。二次元差分で被覆数を作り、未被覆セルを探索し元の面積で加算する。

## 計算量・制約

矩形数 $N$、圧縮格子点数 $S$、成分数 $C$ として時間 $O(N\log N+S+C\log C)$、空間 $O(N+S)$。圧縮格子点は800万以下。
