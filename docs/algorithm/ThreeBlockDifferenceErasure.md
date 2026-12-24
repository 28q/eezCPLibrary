---
title: 3N 個から N 個消して残る前半と後半の和の差を最小化する
documentation_of: ../../daily/algorithm/ThreeBlockDifferenceErasure.hpp
---

長さ 3N の列から N 点を削除し、残る列の先頭 N 点の和から末尾 N 点の和を引いた値を最小にする。 最小差と残す 2N 個の元添字。

## API

`eez::daily::three_block_difference_erasure(p)`

差の絶対値ではなく符号付き値を最小化。長さが 3 の倍数でなければ std::nullopt。長さ≤INT_MAX。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ThreeBlockDifferenceErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,1,2};
    auto a=three_block_difference_erasure(p);
    assert(a && a->difference==-1);
}
~~~

## 成立する理由

前後の境界を固定すると、左側から最小の N 個、右側から最大の N 個を残せばよい。二つの向きからヒープを走らせて各切れ目の和を求め、最適境界で保持要素を再構成する。

## 最大化する問題への対応

[AtCoder ARC074 D「3N Numbers」](https://atcoder.jp/contests/arc074/tasks/arc074_b) は差の**最大化**を求める。P を逆順にしてこの API を呼び、返った `difference` の符号を反転すればよい。逆順では前半と後半が入れ替わるためで、要素自体の符号を変える必要はない。
