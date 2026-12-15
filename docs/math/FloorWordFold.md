---
title: 床関数の格子経路を順序付きで集約 (FloorWordFold)
documentation_of: ../../daily/math/FloorWordFold.hpp
---

床関数に沿う格子経路を、右への一歩 X と上への一歩 Y の列として考え、
列を展開せずに集約します。スカラーの floor sum に限らず、
行列やアフィン変換の積のように、順序を変えられない演算も使えます。

```cpp
#include "daily/math/FloorWordFold.hpp"
#include <string>

int main() {
    auto first = eez::daily::floor_word_fold(
        3, 3, 2, 2, std::string("X"), std::string("Y"), std::string{},
        [](const std::string& left, const std::string& right) { return left + right; });
    return first != "XYXYX";
}
```

## API

`eez::daily::floor_word_fold(n, m, a, b, x, y, identity, op)`。
整数引数は `std::uint64_t` で、`m == 0` の場合は
`std::invalid_argument` を送出します。集約値の型はコピー可能とし、
`op(lhs, rhs)` は結合的で `identity` を両側単位元とします。
`op` は左の列のあとに右の列をつなぐ順番です。

`h(i) = floor((a*i+b)/m)` とすると、最初に Y を h(0) 回並べ、
各 i = 0, ..., n−1 で X を一回、次に Y を h(i+1)−h(i) 回並べます。
`n == 0` でも最初の Y は含めます。例えば `n=3,m=3,a=2,b=2`
なら、集約する列は `XYXYX` です。

各 X / Y を状態遷移行列にすれば、床関数の差に応じて切り替わる
遷移列の合成を求められます。床関数の差が 0/1 の場合は、
Beatty 型の間隔で出現するイベントを含む列としても使えます。
通常の床和は、横幅・高さ・面積の組を使い、結合時に
「左の高さ × 右の横幅」を足すと求められます。

商で決まる一様なステップをまとめ、残りを縦横入れ替えて再帰します。
分母はユークリッド互除法と同様に減少し、連続する同じ要素は
二分累乗で処理します。整数引数の最大値を U とすると、
各再帰で生じる末尾の水平移動回数と、次の再帰の先頭の垂直移動回数は、
ユークリッド互除法のその段の商に比例します。段ごとの商の積は初期分母以下なので、
各二分累乗の演算回数を合計すると `op` の呼び出しは O(log(U+2)) 回です。
同じ要素の二分累乗に使う一時領域は定数個、再帰全体の
補助領域は O(log(m+1)) 個の集約値です。
経路計算には GCC / Clang の符号なし 128 bit 整数を使います。
集約値自体の演算・表現範囲は `op` の実装に従います。
