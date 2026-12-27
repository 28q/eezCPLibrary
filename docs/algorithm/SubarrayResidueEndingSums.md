---
title: 全区間の要素和の剰余を右端別に合計する
documentation_of: ../../daily/algorithm/SubarrayResidueEndingSums.hpp
---

整数列と正の法 $M$ が与えられる。各非空連続区間の要素和の非負剰余を、区間の右端ごとに合計する。

## API

`eez::daily::subarray_residue_ending_sums(a,mod)`

各右端ごとの正確な整数和を int64_t で返す。全区間の和はこの列の合計であり、再度 $M$ で割るわけではない。 元列の値は負でもよい。全区間合計の型は呼び出し側で選べる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubarrayResidueEndingSums.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((subarray_residue_ending_sums({4,3,2},5)==std::vector<std::int64_t>{4,5,6}));
}
~~~

## 成立する理由

現在の累積剰余から過去の累積剰余を引く。負になる差にだけ $M$ を足せばよいので、過去の和と現在より大きい剰余の個数を順序統計用の Fenwick 木で更新する。

**関連問題：** [ABC378E](https://atcoder.jp/contests/abc378/tasks/abc378_e)
