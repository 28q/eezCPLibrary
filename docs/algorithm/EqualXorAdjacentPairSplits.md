---
title: 連続二区間の XOR が等しい分け方を右端別に数える
documentation_of: ../../daily/algorithm/EqualXorAdjacentPairSplits.hpp
---

非負整数列の連続区間を二つの非空区間に分け、それぞれの XOR が等しくなる左端・分割点の組数を、各右端について求める。

## API

`eez::daily::equal_xor_adjacent_pair_splits(a)`

出力 [i] は、右端に要素 i を含む分け方の数。 入力は uint32_t。各右端の件数は uint64_t。全件の和は入力規模によって 64 ビットを超え得る。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualXorAdjacentPairSplits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto t=equal_xor_adjacent_pair_splits({1,1,1}); assert(t[1]==1 && t[2]==1);
}
~~~

## 成立する理由

左右の XOR が一致する条件は区間全体の XOR が 0 と同値。このとき内部のどの境界でも分割できる。右端直後と同じ累積 XOR を持つ過去の境界の個数と添字和から、内部境界数を一括加算する。

**関連問題：** [LC1442](https://leetcode.com/problems/count-triplets-that-can-form-two-arrays-of-equal-xor/)
