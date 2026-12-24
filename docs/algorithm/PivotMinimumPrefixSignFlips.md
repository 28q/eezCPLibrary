---
title: 符号反転で指定接頭辞を全接頭辞和の最小にする
documentation_of: ../../daily/algorithm/PivotMinimumPrefixSignFlips.hpp
---

列中の任意の点の符号を変え、長さ K の接頭辞の和を空接頭辞を含む全接頭辞和の最小にする。 最少回の符号反転位置。

## API

`eez::daily::pivot_minimum_prefix_sign_flips(p,k)`

K は接頭辞の長さで 0≤K≤N。同率最小で可。CF1779C の空接頭辞を比較しない版には先頭値を除いて対応する。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/PivotMinimumPrefixSignFlips.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,3,-4};
    auto a=pivot_minimum_prefix_sign_flips(p,2);
    assert(a && a->size()==2);
}
~~~

## 成立する理由

K の左側は右から累積した和が正にならないこと、右側は左から累積した和が負にならないことが必要十分。各側を順に見て条件が破れた時だけ、すでに見た中で改善幅が最大の項を反転する。どの解もその時までに一個は反転する必要があり、最大幅への交換は以降を不利にしない。
