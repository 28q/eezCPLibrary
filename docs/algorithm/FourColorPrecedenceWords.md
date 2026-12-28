---
title: 四種類の全出現にかかる先行制約を満たす並びを数える
documentation_of: ../../daily/algorithm/FourColorPrecedenceWords.hpp
---

4種類の出現数 $A,B,C,D$ が与えられる。全Aが全C・全Dより前、かつ全Bが全Dより前にある列の個数を求める。

## API

`eez::daily::four_color_precedence_words(a,b,c,d)`

法 998244353 での個数。同じ種類の個体は区別しない。 各出現数は非負で、合計は法未満。

**計算量：** 固定法で $O(A+B+C+D)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/FourColorPrecedenceWords.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(four_color_precedence_words(1,1,1,1)==5);
}
~~~

## 成立する理由

最後のAより前に置くBの数を固定すると、そこまではAとBを並べるだけ。その後は残るBをDの前に置いた固定列にCを差し込む。Aが空の場合も後半のみを数えればよい。

**関連問題：** [ABC405E](https://atcoder.jp/contests/abc405/tasks/abc405_e)
