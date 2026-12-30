---
title: 二群から一組ずつ選ぶ比 (a+c)/(a+b+c+d) の K 番目
documentation_of: ../../daily/algorithm/RankedMixtureConcentration.hpp
---

正の総量 a+b を持つ対 (a,b) の二集合が与えられる。各集合から1対を選び、(a+c)/(a+b+c+d) の大きい順で K 番目を求める。

## API

`eez::daily::ranked_mixture_concentration(a,b,k)`

最大値を 1 番とし、0 から 1 の比率を long double で返す。百分率表示には 100 倍する。 各容器は {溶質,溶媒} の非負整数で総量は正。等しい濃度も各組を別に数える。範囲外は nullopt。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $I\le80$ 回の反復で $O(I(M\log M+N\log(M+1)))$ 時間、$O(M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RankedMixtureConcentration.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=ranked_mixture_concentration({ {1,0} },{ {0,1} },1); assert(q && *q>0.499999L && *q<0.500001L);
}
~~~

## 成立する理由

基準濃度 $c$ に対して各容器の余剰を $(1-c)\,溶質-c\,溶媒$ と置く。混合後に $c$ 以上かは余剰和の符号で決まる。片側をソートして条件を満たす組数を求め、濃度を二分探索する（有限精度の近似）。

**関連問題：** [ABC294F](https://atcoder.jp/contests/abc294/tasks/abc294_f)
