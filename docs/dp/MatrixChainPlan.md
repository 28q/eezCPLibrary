---
title: 行列積の最適な括り方
documentation_of: ../../daily/dp/MatrixChainPlan.hpp
---

## 問題

積として連なる行列の寸法列が与えられる。スカラー乗算回数が最小になる括り方とその回数を求める。

## API

`matrix_chain_plan(dimensions)`

行列 \(i\) の形は `dimensions[i] × dimensions[i+1]`。寸法は正で、長さ 1 なら行列のない積。
`steps` は半開区間 \([l,k)\) と \([k,r)\) の積を表し、子の計算が済む順で出力される。
最小回数が \(2^{64}-1\) を超えるときだけ `nullopt`。各候補の積と和をあふれ前に検査する。行列自体は掛けない。

## 計算量

時間 \(O(n^3)\)、領域 \(O(n^2)\)。

## 使用例

~~~cpp
#include "daily/dp/MatrixChainPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<std::uint64_t> d{10,100,5,50};
    const auto p=eez::daily::matrix_chain_plan(d).value();
    assert(p.cost==7500 && p.steps.size()==2 && p.steps[0].end==2);
}
~~~
