---
title: 三角波の時間依存制約付き一次元遷移の到達性
documentation_of: ../../daily/algorithm/TideCauseway.hpp
---

## 問題

地点ごとの基礎水深・三角波の潮位・許容水深が与えられる。毎秒待機または1地点進んで対岸まで安全に渡れるか求める。

## API

`tide_causeway(depth,k,limit)` は到達可否を返す。

岸は常時安全。水深と潮位振幅 k は非負で、出発前に任意に待てる。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(1)$。

## なぜ正しいか

常時安全な地点で位相を選び直せる。隣の危険地点での最早到着位相は前の位相の次と、その地点が干出する位相の遅い方。そこが再冠水後なら通れない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TideCauseway.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(tide_causeway(std::vector<int>{3,3},2,4));
}
~~~
{% endraw %}
