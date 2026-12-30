---
title: H 個の同ラベルを他ラベル1個に交換する指定頻度達成の最少回数
documentation_of: ../../daily/algorithm/SurplusColorBarter.hpp
---

色別の在庫と最低必要数が与えられる。任意の 1 色の品 $H$ 個を消費し、別の 1 色の品 1 個を得る。余りは許す。 可能なら最少交換回数を求める。

## API

名前空間は `eez::daily`。`minimum_color_barter(stock,need,h)`。長さ不一致・$H=0$・不可能は `nullopt`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/SurplusColorBarter.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_color_barter(A{5,0,0},A{1,1,1},2)==2);
}
~~~

## 正当性と計算量

各余剰色 $i$ の直接交換可能回数 $\lfloor(p_i-q_i)/H\rfloor$ の和が、全色の不足合計 $S$ 以上なら、不足品を 1 個ずつ直接補える。逆に、ある色で $u$ 回支払い、$v$ 個受領したなら $p_i-Hu+v\ge q_i$。余剰色では正味 $u-v$ はこの上限以下、不足色の正味受領 $v-u$ は不足額以上である。従って中継を許しても条件は緩まず、最小回数は $S$。

色数 $D$ に対して時間 $O(D)$、追加空間 $O(1)$。
