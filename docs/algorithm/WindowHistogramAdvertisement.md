---
title: 各固定長窓に収まるヒストグラム内の最大長方形
documentation_of: ../../daily/algorithm/WindowHistogramAdvertisement.hpp
---

高さが非負の板を並べたヒストグラムに対し、幅 $K$ の各窓内に完全に収まる軸平行長方形の最大面積を求める。

## API

`eez::daily::window_histogram_advertisement(heights,width)`

左端順の最大面積列を int64_t で返す。窓が配列より長ければ空列。 各板幅は 1。高さは非負 int、窓幅は正の int。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log^2 N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/WindowHistogramAdvertisement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((window_histogram_advertisement({2,1,4,4},3)==std::vector<std::int64_t>{4,8}));
}
~~~

## 成立する理由

一枚を高さの基準に、その高さ以上が続く最大区間を左右の単調スタックで求める。その区間と窓との重なり幅は、窓の移動に対して増加・一定・減少の三部分になる。各部分の面積を線分として登録し、窓ごとに最大値を取る。

**関連問題：** [CSES3227](https://cses.fi/problemset/task/3227)
