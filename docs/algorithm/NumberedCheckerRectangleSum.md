---
title: 行優先の番号盤から市松模様に残る値の矩形和を得る
documentation_of: ../../daily/algorithm/NumberedCheckerRectangleSum.hpp
---

幅 W でセル番号を行優先に1から振った巨大な盤で、座標和が偶数の値だけを残す。指定された長方形の値の和を求める。

## API

`numbered_checker_rectangle_sum(width,top,left,bottom,right,mod)`。座標は非負の uint64、右端は幅以下。盤面を実体化しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NumberedCheckerRectangleSum.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(numbered_checker_rectangle_sum(3,0,0,2,3,100)==9);
}
~~~
{% endraw %}

## 正当性

残るのは偶数行×偶数列と奇数行×奇数列。各軸の同じ偶奇の添字は2刻みで、先頭 f、個数 n の添字総和は n(f+n−1)。番号は行と列のアフィン関数なので二つの直積の総和を分解して足す。

## 計算量・制約

時間・空間とも $O(1)$。法は32ビットの正整数。
