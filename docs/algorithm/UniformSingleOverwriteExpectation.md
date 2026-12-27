---
title: 区間の一要素を一様に選ぶ上書き後の期待値
documentation_of: ../../daily/algorithm/UniformSingleOverwriteExpectation.hpp
---

各操作で半開区間内から一つの添字を独立に一様に選び、指定値で上書きする。全操作後の各要素の期待値を求める。

## API

`eez::daily::uniform_single_overwrite_expectation(a,operations)`

項目ごとの期待値を素数 998244353 上で返す。乱択シミュレーションは不要。 操作の形式は {l,r,x}、0 始まりで l<r。値は任意の int。$N<998244353$ とする。

**計算量：** $O((N+Q)\log N)$ 時間、$O(N)$ 作業空間。

## 使用例

~~~cpp
#include "daily/algorithm/UniformSingleOverwriteExpectation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=uniform_single_overwrite_expectation({3,5},{ {0,2,7},{1,2,-1} }); assert((p==std::vector<int>{5,998244352}));
}
~~~

## 成立する理由

長さ $d$ の区間への更新では期待値 $e$ が $((d-1)e+x)/d$ に変わる。区間ごとにこのアフィン変換を時系列順に合成し、各点に作用させる。

**関連問題：** [ABC332F](https://atcoder.jp/contests/abc332/tasks/abc332_f)
