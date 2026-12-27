---
title: 全部分列和のどれかで立つビットの集合を求める
documentation_of: ../../daily/algorithm/SubsequenceSumUnionBits.hpp
---

非負32ビット列に対し、各位置を高々一度選んで得られる全ての和のビット OR を求める。

## API

`eez::daily::subsequence_sum_union_bits(a)`

空列は0。結果の型は uint64_t。 各要素は非負整数。選択順は問わない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 32ビット固定で $O(N)$ 時間、$O(1)$ 補助空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubsequenceSumUnionBits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(subsequence_sum_union_bits({1,2,4})==7);
}
~~~

## 成立する理由

ビット b を含む項があれば単項で成立する。そうでなければ各項の下位 b ビット分の合計が2の b 乗以上のときだけ到達できる。初めてこの値を越えるまで足すと和の下位部分がちょうど1回だけ繰り上がる。桁ごとの桁上がり集計でこれを全ビットに判定する。

**関連問題：** [LC2505](https://leetcode.com/problems/bitwise-or-of-all-subsequence-sums/)
