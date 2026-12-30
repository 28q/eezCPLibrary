---
title: 盤外への有向遷移を持つ頂点数を指定した機能グラフ構成
documentation_of: ../../daily/algorithm/ExactExitArrowDesign.hpp
---

H×W盤の各マスに東西南北の矢印を一つ置く。出発点から矢印に従ったとき、ちょうど K 箇所の出発点でいずれ盤外へ出る配置を構成する。

## API

`exact_exit_arrow_design(h,w,k)`。全マスを一度訪問する順序は返さず、最終矢印を返す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExactExitArrowDesign.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=exact_exit_arrow_design(2,3,4); assert(v && !exact_exit_arrow_design(2,3,5));
}
~~~
{% endraw %}

## 正当性

蛇行順で最初の K マスを順序の先頭から盤外へつなぐ。残りが2以上なら一列の末尾で隣同士を相互に向けることで全て閉路へ流せる。残りが1のとき、自分自身へ向く矢印がなく、単独では閉路を構成できない。

## 計算量・制約

時間 $O(HW)$、出力を除く追加空間 $O(1)$。
