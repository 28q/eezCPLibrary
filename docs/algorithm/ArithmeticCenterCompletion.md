---
title: 中央の整数を補い、等差となる3マス線を最多にする
documentation_of: ../../daily/algorithm/ArithmeticCenterCompletion.hpp
---

中央が未定の3×3整数盤に対し、3行・3列・2本の対角線のうち等差数列となる本数を最大化する中央値を一つ求める。

## API

`arithmetic_center_completion(matrix)`。入力の中央値は参照しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ArithmeticCenterCompletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=arithmetic_center_completion({{1,2,3},{2,99,4},{3,4,5}}); assert(p.first==8 && p.second==3);
}
~~~
{% endraw %}

## 正当性

中央を通らない4線は固定。残る各線は両端の平均が整数のときだけ成立し、その値は一意。4候補を値ごとにまとめて最多のものを採用すればよい。

## 計算量・制約

時間・追加空間ともに $O(1)$。
