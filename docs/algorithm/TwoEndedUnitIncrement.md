---
title: 接頭辞または接尾辞に 1 加算する
documentation_of: ../../daily/algorithm/TwoEndedUnitIncrement.hpp
---

整数列 $P,Q$ に対し、一手ごとに非空な接頭辞または接尾辞を選んで 1 加算し、目標列へ至る最小回数を求める。

## API

`eez::daily::two_ended_unit_increment(p,q)`

到達不能・長さ違いは `std::nullopt`。batches の各項は (left,right,times)。常に left=0 または right=N。全区間を一操作と数える。 $N>\mathrm{INT\_MAX}$ は `std::length_error`。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoEndedUnitIncrement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,0}, q{2,1,3};
    assert(two_ended_unit_increment(p,q)->moves==4);
    assert(!two_ended_unit_increment(p,std::vector<int>{0,1,0}));
}
~~~

## 成立する理由

必要量 $d_i=Q_i-P_i$ の隣接差が正ならその境界からの suffix 開始が、負ならその境界での prefix 終了が少なくとも絶対値だけ必要。prefix 終了の合計が $d_0$ を超えれば不可能。そうでなければ各必須境界分を使い、残りを全区間で足す。内部の境界で余分に prefix 終了・suffix 開始を対にすると全区間一手の仕事が二手になり、改善はない。
