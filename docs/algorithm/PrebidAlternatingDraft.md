---
title: 交互指名の前に後手が値を増やせるとき、先手の取り分優位を最小化する
documentation_of: ../../daily/algorithm/PrebidAlternatingDraft.hpp
---

共通評価の非負整数品を二人が一個ずつ交互に取り、先手は取り分の差を最大化、後手は最小化する。ゲーム前に後手は評価値を合計 $K$ まで増やせる。 最終差の最小値と達成する元添字別の増加量を返す。

## API

`prebid_alternating_draft(values,budget)`。各値は32ビット非負、100万件まで。値上げは任意で全予算を使い切る必要はない。

~~~cpp
#include "daily/algorithm/PrebidAlternatingDraft.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{8,4,1}; assert(prebid_alternating_draft(a,3).gap==2);
}
~~~

## 正当性と計算量

固定値なら高い品から順番に取ることが最適。降順の隣接二品の差を合計し、奇数個なら最後の値を足したものが差になる。一単位の値上げがこの差を変えられるのは高々1で、奇数なら最小値も下限。各組の後ろの値だけを前の値まで引き上げれば、使える予算の範囲でこの下界に一致する。

時間 $O(N\log N)$、空間 $O(N)$。
