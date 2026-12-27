---
title: 最小要素への乗算を多数回繰り返した後の各添字の値を求める
documentation_of: ../../daily/algorithm/RepeatedMinimumMultipliers.hpp
---

非負整数の列に対し、最小値（同点なら最小添字）を一つ選び共通の非負倍率を掛ける操作を、指定回数ちょうど行う。 選択の比較は真の整数値で行い、最後の各値を法1,000,000,007で返す。

## API

`repeated_minimum_multipliers(a,k,m)`。値と倍率は非負32ビット、手数は非負64ビット。空列に正回の操作は不可。

~~~cpp
#include "daily/algorithm/RepeatedMinimumMultipliers.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,1,3,5,6}; assert((repeated_minimum_multipliers(a,5,2)==std::vector<std::uint32_t>{8,4,6,5,6}));
}
~~~

## 正当性と計算量

倍率0・1、最小値0を個別に処理する。倍率2以上では、次の乗算が現在の最大値を超えない間だけ (値,番号) のヒープで実行する。その後は最小値を掛けると常に末尾へ回り、一巡した全体は元の共通倍率倍となる。残りの一巡分はまとめて累乗し、余りだけ現在順の先頭に割り当てる。

値の最大 $V$ に対し時間 $O(N\log(V+2)\log(N+2)+\log(K+2))$、空間 $O(N)$。
