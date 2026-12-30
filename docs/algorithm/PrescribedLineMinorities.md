---
title: 全行・全列で min(0 の個数,1 の個数) を指定した二値行列構成
documentation_of: ../../daily/algorithm/PrescribedLineMinorities.hpp
---

二値長方形の各行で少ない方の色を A 個、各列で少ない方の色を B 個とする盤を一つ求める。各線でどちらの色が少ないかは固定しない。

## API

`prescribed_line_minorities(h,w,a,b)`。正のサイズ。少数色数が半分を超えれば nullopt。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PrescribedLineMinorities.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=prescribed_line_minorities(3,4,1,1); assert(a && (*a)[0].size()==4);
}
~~~
{% endraw %}

## 正当性

最初の A 列と残りの列、最初の B 行と残りの行で四区画に分け、斜めの二区画だけを1にする。どの行も個数 A と W−A、どの列も B と H−B を持つ。

## 計算量・制約

時間・出力空間 $O(HW)$。
