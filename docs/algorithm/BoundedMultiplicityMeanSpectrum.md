---
title: 値ごとの個数に上限がある多重集合を、整数の平均ごとに数える
documentation_of: ../../daily/algorithm/BoundedMultiplicityMeanSpectrum.hpp
---

値 $1$ から $N$ のそれぞれを0個から $K$ 個まで選ぶ。同じ値の個体は区別しない。 空でない多重集合の平均が各 $x=1,\ldots,N$ にちょうど等しい場合の数を指定の法で返す。

## API

`bounded_multiplicity_mean_spectrum(n,k,mod)`。$N,K$ は100以下、法は正の32ビット（素数不要）。返値の添字0は平均1。

~~~cpp
#include "daily/algorithm/BoundedMultiplicityMeanSpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto a=bounded_multiplicity_mean_spectrum(3,1,998244353);assert((a==std::vector<std::uint32_t>{1,3,1}));
}
~~~

## 正当性と計算量

平均 $x$ になる条件は、左側の不足量の総和と右側の超過量の総和が等しいこと。距離 $1$〜$d$ の各品を高々 $K$ 個選ぶ和分布を全 $d$ で作る。各更新は距離を法とする累積窓で線形。左右分布の内積を取り、中央の個数の $K+1$ 通りを掛けて空集合一つを除く。

時間・空間 $O(N+KN^3)$。
