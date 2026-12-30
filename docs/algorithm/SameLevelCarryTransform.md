---
title: K 個の同値要素を次の値へ繰り上げる多重集合変換
documentation_of: ../../daily/algorithm/SameLevelCarryTransform.hpp
---

各レベルの個数 $P_i,Q_i$ と $K\ge2$ に対し、同レベルの品 $K$ 個を 1 段上の品 1 個にできる。 ちょうど目標になる合成回数または不可能を求める。

## API

名前空間は `eez::daily`。`same_level_carry_moves(p,q,k)`。表示範囲外の個数は 0 とみなし、末尾の 0 詰めは不要。$k<2$ は `nullopt`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/SameLevelCarryTransform.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(same_level_carry_moves(A{4},A{0,0,1},2)==3);
}
~~~

## 正当性と計算量

レベルを下から確定する。各段の供給は元の品と下からの繰り上がりで、目標未満なら不可能、余った品はすべて $K$ 個ずつ合成する以外にない。余り 0 と最上位外への繰り上がり 0 が必要十分。繰り上がり回数の合計が唯一可能な手数である。

入力段数の最大を $D$ として時間 $O(D)$、追加空間 $O(1)$。
