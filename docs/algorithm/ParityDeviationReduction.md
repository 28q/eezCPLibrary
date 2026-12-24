---
title: 偶数半減・奇数倍化で値域を最小にする
documentation_of: ../../daily/algorithm/ParityDeviationReduction.hpp
---

正整数に対し、選んだ値が偶数なら半分に、奇数なら 2 倍にできる。 最終的な最大値と最小値の差の最小値を求める。

## API

名前空間は `eez::daily`。`minimum_parity_deviation(values)`。0 の入力は `invalid_argument`。空なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ParityDeviationReduction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_parity_deviation(A{1,2,3,4})==1);
}
~~~

## 正当性と計算量

最初に奇数を倍にして各要素の可能な最大値を用意する。以降の選択肢は半減鎖で尽くされる。現状の最大値を下げない限り、他の値だけを下げても幅は小さくならない。最大値を半分にする候補を逐一試し、最大値が奇数ならそれ以上改善できない。

要素数 $N$、最大入力 $M$ として時間 $O(N\log M\log N)$、追加空間 $O(N)$。 対数の引数は計算量表記では最低 2 とする。
