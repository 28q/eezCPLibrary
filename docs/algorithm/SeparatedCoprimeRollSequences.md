---
title: 隣接 GCD=1 かつ等値の添字差≥3 を満たす 1,…,6 の列数
documentation_of: ../../daily/algorithm/SeparatedCoprimeRollSequences.hpp
---

長さ $N$ の6面出目列で、隣接二項は互いに素、等しい出目の間隔は3以上となるものを数える。

## API

`eez::daily::separated_coprime_roll_sequences(n)`

結果は 1000000007 で割った余り。 $N\ge0$。空列は1通り。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SeparatedCoprimeRollSequences.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(separated_coprime_roll_sequences(4)==184);
}
~~~

## 成立する理由

直近2個を保持すれば次に使える出目が決まる。初手だけ番兵を置き、全末尾状態の個数を加算する。

**関連問題：** [LC2318](https://leetcode.com/problems/number-of-distinct-roll-sequences/)
