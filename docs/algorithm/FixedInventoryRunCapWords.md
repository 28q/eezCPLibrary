---
title: 二値の個数と各値の連長上限を固定して列を数える
documentation_of: ../../daily/algorithm/FixedInventoryRunCapWords.hpp
---

0と1の総数と、それぞれが連続してよい最大長を与える。両方の連長制約を満たす並べ方を数える。

## API

`eez::daily::fixed_inventory_run_cap_words(zeros,ones,cap_zero,cap_one,mod=1000000007)`

指定法での個数。両方0個なら空列の1通り。 各個数・各上限は非負。法は正で合成数でもよい。

**計算量：** $O((Z+1)(O+1))$ 時間・空間（0の数 $Z$、1の数 $O$）。

## 使用例

~~~cpp
#include "daily/algorithm/FixedInventoryRunCapWords.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(fixed_inventory_run_cap_words(3,3,2,2)==14);
}
~~~

## 成立する理由

末尾0と末尾1の数を別に持つ。末尾0を1個増やすとき、全候補から新しい0連が上限を超える場合を引く。この違反は、それだけの0連を外した末尾1の状態に一致する。

**関連問題：** [LC3130](https://leetcode.com/problems/find-all-possible-stable-binary-arrays-ii/)
