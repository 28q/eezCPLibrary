---
title: 全品を二個ずつ組にして、組ごとのまとめ売り単位数の合計を最大化する
documentation_of: ../../daily/algorithm/PairedBundleQuotients.hpp
---

偶数個の非負整数を二個ずつ組にする。各組 $(x,y)$ の販売単位数は $\lfloor(x+y)/K\rfloor$。 全組の合計の最大値と、実現する元添字対を返す。

## API

`paired_bundle_quotients(values,k)`。値・単価は32ビット、単価は正、長さは偶数かつ100万以下。

~~~cpp
#include "daily/algorithm/PairedBundleQuotients.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{2,2,1,1}; assert(paired_bundle_quotients(a,3).total==2);
}
~~~

## 正当性と計算量

単独の整数商の総和は組分けによらない。残る利得は二つの余りの合計が $K$ 以上になる組数。最小の余りと最大の余りを見て不達なら最小の余りは誰とも成功しない。達すれば、最適解中の二組を交換してこのペアを採用できる。残った不成功要素は自由に組ませる。

時間 $O(N\log N)$、空間 $O(N)$。
