---
title: 重根に対応した部分分数分解と再合成
documentation_of: ../../daily/fps/PartialFractions.hpp
---

## 問題

分母の根と重複度が分かっている有理関数 P/Q を多項式と各極の負べきの和に分解する。
同じ根を何度も持つ場合も、根の近くで必要な係数を Hermite 多点評価で一括して取り出す。

## API

法 998244353、名前空間は `eez::daily::fps998`。

- `partial_fractions(p,q,poles)` は `PartialFractions` を返す。p と q は低次順。分母は非零で、最高次係数は 1 以外でもよい。
- poles は `Pole{root,order}` の列。Q の相異なる根をそれぞれ正の重複度とともに一度ずつ渡す。分子と約分できる根も含める。根が不足する場合や重複度が異なる場合は例外。根の探索は行わない。
- 結果の `polynomial` は多項式部分。`parts[i]` は入力順で、`coefficients[j]` が $(x-\\mathrm{root})^{-j-1}$ の係数。打ち消しで 0 になる係数も残す。
- `.combine()` は分母の最高次係数を 1 とした同値な分子と分母の組を返す。

## 計算量

入出力の多項式と根の総重複度の最大長を D として、分解・再合成とも $O(D\\log^2 D)$ 時間、$O(D\\log D)$ 以内の追加領域。
分解は各根で重複度の 2 倍の項を評価するため、重複度の和は 200 万以下。各畳み込みの全長は $2^{23}$ 以下。

## 使用例

~~~cpp
#include "daily/fps/PartialFractions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    std::vector<Pole> poles{ {1,2} };
    auto f=partial_fractions({3,4},{1,-2,1},poles);
    assert(f.parts[0].coefficients==Series({4,7}));
    auto [p,q]=f.combine();
    assert(p==Series({3,4}) && q==Series({1,-2,1}));
}
~~~
