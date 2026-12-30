---
title: 長さ1〜3の区間への mod 10 の同時±1による列変換
documentation_of: ../../daily/algorithm/DecimalThreeWindowTurns.hpp
---

0～9 の色列で、連続する 1～3 点を一緒に一段進めるか戻して目標配色にする。 最小回転回数。

## API

`eez::daily::decimal_three_window_turns(p,q)`

個々の色は 9 の次が 0、0 の前が 9。列の端はつながない。範囲外・長さ違いは `std::nullopt`。 N が INT_MAX を超えると `std::length_error`。

**計算量：** 十色固定で $O(10^3N)$ 時間、$O(10^2)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DecimalThreeWindowTurns.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{9,9,9,1},q{0,0,0,2};
    assert(decimal_three_window_turns(p,q)==2);
}
~~~

## 成立する理由

どの区間の回転も可換なので、始点順にまとめる。同じ区間の正味回転が $x$ なら費用は $\min(x,10-x)$。左から、以前の手の効果を現在と次の二点について記録する。ここから始まる長さ 2,3 の回転量を試すと、長さ 1 の回転量はこの点を合わせるため一意に決まる。長さ 1 の選択は十色環上の距離変換で前計算し、次の二点の状態だけを渡す。
