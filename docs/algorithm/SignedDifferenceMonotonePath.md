---
title: 単調路上で二枚の盤の差に符号を選んで釣り合わせる
documentation_of: ../../daily/algorithm/SignedDifferenceMonotonePath.hpp
---

同サイズの二枚の整数盤の左上から右下へ右・下に進む。各訪問マスで両盤の値の差を加えるか引くか選び、終点での合計の絶対値を最小化する。

## API

`signed_difference_monotone_path(a,b)`。空盤不可。絶対差の最大値×訪問マス数は100万以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SignedDifferenceMonotonePath.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(signed_difference_monotone_path({{1,3}},{{0,0}})==2);
}
~~~
{% endraw %}

## 正当性

上・左の到達可能な合計を和集合にし、そのビット集合を絶対差だけ左右にシフトする。全経路と各符号の選択はこの二通りずつの分岐に尽くされる。

## 計算量・制約

$S=HW$、合計の絶対値上限を $B$ とすると時間 $O(S\lceil(2B+1)/64\rceil)$、空間 $O(W\lceil(2B+1)/64\rceil)$。
