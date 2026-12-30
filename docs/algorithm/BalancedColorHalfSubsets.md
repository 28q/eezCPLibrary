---
title: 等サイズ分割で両集合の異なる値の個数が一致する分割数
documentation_of: ../../daily/algorithm/BalancedColorHalfSubsets.hpp
---

色別の個数が与えられる。個体を区別して半数を左袋、残りを右袋に入れ、両袋の種類数を等しくする。 選び方の数を与えた法で返す。

## API

名前空間は `eez::daily`。`equal_palette_half_selections(counts,mod)`。合計個数 $S\le60$（超過は `length_error`）、法は正。奇数個なら 0。左右は区別する。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/BalancedColorHalfSubsets.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(equal_palette_half_selections(A{2,2},97)==6);
}
~~~

## 正当性と計算量

ある色の $f$ 個のうち $x$ 個を左へ入れる方法は二項係数。$x=0$ のとき左右の種類数差は $-1$、$x=f$ は $+1$、他は変わらない（空の色は無視）。左側の品数と種類数差による DP を行い、品数が半数かつ差 0 のセルを取る。パスカル加算を使うので法が素数である必要はない。

正の色数 $D$、合計 $S>0$ として時間 $O(S^2 D)$、追加空間 $O(SD+S^2)$。別に入力全体を 1 回走査する。
