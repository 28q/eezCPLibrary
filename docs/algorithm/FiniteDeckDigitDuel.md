---
title: 有限の数字山札から一枚ずつ配った時の勝率を求める
documentation_of: ../../daily/algorithm/FiniteDeckDigitDuel.hpp
---

数字1から9の札が各 $K$ 枚あり、二人が既に四枚ずつ持つ。残りから一枚ずつ無復元で配り、各手札の値を $\sum_d d\,10^{c_d}$ とする。 先手が厳密に大きな値を得る確率を既約分数で返す。

## API

`finite_deck_digit_duel(k,first,second)` は分子・分母を返す。それぞれ数字1..9の4要素、$K\le10^8$。枚数矛盾・残り2枚未満は例外。

~~~cpp
#include "daily/algorithm/FiniteDeckDigitDuel.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::array<std::uint8_t,4> a{1,1,2,2},b{4,4,5,5}; auto p=finite_deck_digit_duel(2,a,b); assert(p.first<=p.second && p.second>0);
}
~~~

## 正当性と計算量

引く数字の順序つき対をすべて試す。第一の数字を引いた後、その数字の残数だけ1減らして第二の選択肢数を掛ける。勝つ対だけ重みを加え、残り枚数 $R$ に対する $R(R-1)$ で割る。

数字種類数と手札枚数は固定。時間・空間 $O(1)$。
