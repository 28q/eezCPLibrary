---
title: 値を十進桁数に変えて 2 袋を一致させる
documentation_of: ../../daily/algorithm/DigitLengthBagMeeting.hpp
---

両袋の任意の正整数を、その十進表記の桁数に置き換えられる。 両袋が等しくなるまでの最少置換数を求める。

## API

名前空間は `eez::daily`。`digit_length_meeting_cost(p,q)`。長さ不一致、または 0 を含む場合は `nullopt`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/DigitLengthBagMeeting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(digit_length_meeting_cost(A{99,3},A{2,100})==2);
}
~~~

## 正当性と計算量

共通の個体はその場で対応を決めてよい。各値は、自身より小さい固有の親（桁数）へしか進めない（1 は固定点）。値を大きい順に扱えば、その場所へ来る全個体はもう確定済み。左右の差だけを親へ送るのがその辺の通過数の下界であり、両側を同時に送る必要はない。各辺の下界を同時に達成する。

総要素数 $N$、途中で現れる値の種類数 $D$ に対し、32 bit 入力では時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
