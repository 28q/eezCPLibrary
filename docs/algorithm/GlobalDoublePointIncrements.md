---
title: 全列を倍にする操作と一点加算を組み合わせる
documentation_of: ../../daily/algorithm/GlobalDoublePointIncrements.hpp
---

非負の初期列から、一点への 1 加算と全要素同時の 2 倍化で指定した高さ列を作る。 最短手数と段階別の圧縮加算回数。

## API

`eez::daily::global_double_point_increments(p,q)`

長さ違い・負数・目標の方が小さい位置は `std::nullopt`。counts[s][i] 回だけ位置 i を増やし、次の段階があれば全列を一回倍化する。 $N>\mathrm{INT\_MAX}$ は `std::length_error`。

**計算量：** 最大目標値のビット長を $B\ge1$ として $O(NB)$ 時間、出力を含め $O(NB)$ 空間。空列では定数。

## 使用例

~~~cpp
#include "daily/algorithm/GlobalDoublePointIncrements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0}, q{1,5};
    auto a=global_double_point_increments(p,q);
    assert(a && a->moves==5);
}
~~~

## 成立する理由

全列の倍化回数 $d$ を固定する。倍化前に置いた単位は最終的に $2^d$ になるので、位置 $i$ の初段の加算数は $\lfloor Q_i/2^d\rfloor-P_i$。負なら不能。残差の下位 $d$ ビットは、それぞれ対応する段階で 1 回足すのが最少（同一段の 2 回加算は前段の 1 回にまとめられる）。何も正になっていない段の倍化は無用なので最終値のビット長まで調べれば十分。

**関連問題：** [LeetCode 1558](https://leetcode.com/problems/minimum-numbers-of-function-calls-to-make-target-array/)（初期列が全 0）
