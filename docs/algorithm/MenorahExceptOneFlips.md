---
title: 点灯した一箇所を残して他の全ビットを反転する
documentation_of: ../../daily/algorithm/MenorahExceptOneFlips.hpp
---

値が 1 の添字を選び、その添字以外の全ビットを反転して P を Q にする。 最小手数の添字列。

## API

`eez::daily::menorah_except_one_flips(p,q)`

二値列の長さが異なる、不正値を含む、または不能なら `std::nullopt`。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/MenorahExceptOneFlips.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,0},q{1,1,1};
    auto a=menorah_except_one_flips(p,q);
    assert(a && a->size()==1 && a->front()==0);
}
~~~

## 成立する理由

1 の個数 $a$ は一手で $N-a+1$ に変わり二手で元に戻る。偶数手では各不一致位置を奇数回選ぶ必要がある。一方 1→0 と 0→1 の点を対にしてこの順に選べば二手で両方だけを変えられる。奇数手では各一致位置を奇数回選ぶ必要がある。この場合、目標の 1 の数が $N-a+1$ なら共通の 1 があり、最初にそこを選ぶと残りは前述の対操作で下界に達する。
