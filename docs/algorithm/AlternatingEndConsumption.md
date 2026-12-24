---
title: 直前の量を上回るまで左右交互に食べる
documentation_of: ../../daily/algorithm/AlternatingEndConsumption.hpp
---

正の重さの列を、左からと右からで交互に消費する。各手は前の手の合計を超える最短区間、足りなければ残り全部とする。 各手の元区間、向き、消費量。

## API

`eez::daily::alternating_end_consumption(p)`

最初は左、直前量 0。元添字の半開区間 [left,right) を返す。非正値なら std::nullopt。N≤INT_MAX。

**計算量：** $O(N)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingEndConsumption.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,2,3,4};
    auto a=alternating_end_consumption(p);
    assert(a && a->size()==3 && a->back().amount==5);
}
~~~

## 成立する理由

重みが正なので端からとって合計が初めて直前量を超えた所がただ一つの合法な停止位置。各要素に一度だけ触れる左右ポインタで全ターンを求められる。
