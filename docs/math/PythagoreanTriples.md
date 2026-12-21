---
title: ピタゴラス数の列挙
documentation_of: ../../daily/math/PythagoreanTriples.hpp
---

## 問題

斜辺または周長の上限に対して、正整数の辺長を持つ直角三角形
\\((a,b,c)\\) を重複なく列挙する。原始ピタゴラス数だけを列挙することもできる。

## API

`for_each_pythagorean_triple(limit, bound, mode, visit)`:
上限は uint64_t。bound は PythagoreanBound::hypotenuse または
PythagoreanBound::perimeter。mode は PythagoreanMode::primitive または
PythagoreanMode::all。上限値そのものは含む。`primitive` は $\gcd(a,b,c)=1$ の組のみ、`all` は同じ形の整数倍も別の組として列挙する。

visit は a<=b に整えた PythagoreanTriple を 1 個ずつ受け取る。
戻り値が偽なら、その呼び出しを最後に直ちに打ち切って `false` を返す。該当する三角形が0件の場合も含め、完走時は `true`。
出力順は保証しない。斜辺や周長の大小順が必要なら呼び出し側で処理する。

## 計算量

列挙する三角形が $T$ 個なら時間 $O(T)$（コールバックを除く）。訪問した Berggren 木の段数を根を1段目として $H$ とすると、補助空間は $O(H)$。1個も列挙しない場合は時間・空間ともに $O(1)$。

原始ピタゴラス数は \\((3,4,5)\\) を根とする Berggren の三分木に一度ずつ現れる。
三つの変換はいずれも斜辺と周長を増やすため、上限を超える子は部分木ごと省略できる。
非原始の三角形の列挙では、各原始三角形の正整数倍を追加する。
64 ビットの上限付近では子の値を作る前に、変換式の非負項が上限内かを確認する。

## 使用例

~~~cpp
#include "daily/math/PythagoreanTriples.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    unsigned count=0;
    const auto complete=for_each_pythagorean_triple(
        30,PythagoreanBound::perimeter,PythagoreanMode::all,
        [&](PythagoreanTriple){++count;return true;});
    assert(complete&&count==3);
}
~~~
