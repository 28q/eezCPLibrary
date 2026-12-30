---
title: 両端に触れない極大同値区間のビット反転による列変換
documentation_of: ../../daily/algorithm/EnclosedRunInversion.hpp
---

二値列で、先頭・末尾に触れない極大な同色区間だけを全反転して目標列にする。 合法な最短区間列。

## API

`eez::daily::enclosed_run_inversion(p,q)`

各手の結果の区間は半開。非二値・長さ違い・不能は `std::nullopt`。

**計算量：** $O(N)$ 時間、出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EnclosedRunInversion.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,1,1,0},q(4);
    auto a=enclosed_run_inversion(p,q);
    assert(a && a->front().first==1 && a->front().second==3);
}
~~~

## 成立する理由

一手は元の色の境界を二つ消し、新しい境界は作らない。目標境界は元から存在し続ける必要があり、それらの間ごとに消える境界数が偶数でなければならない。先頭の色を維持し、各領域の消す境界を左から二つずつ結べば、その区間は実行時にも極大な内部連である。手数は消える境界数の半分で強制される。
