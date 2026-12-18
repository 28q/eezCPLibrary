---
title: 床関数の格子経路を順序付きで集約 (FloorWordFold)
documentation_of: ../../daily/math/FloorWordFold.hpp
---

$h(i)=\left\lfloor(ai+b)/m\right\rfloor$ とする。非負整数 $n,a,b$ と正整数 $m$、2種類のステップ $X,Y$ に対して、
原点から高さ $h(0)$ まで上がり、各 $i$ で右へ一歩進んでから高さ $h(i+1)$ まで上がる経路を、順序を保って集約する。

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
`n,m,a,b` は `std::uint64_t`。負の係数・切片は対象外で、`m == 0` は `std::invalid_argument`。集約値の型はコピー可能とし、
`op(lhs, rhs)` は結合的で `identity` を両側単位元とします。
`op` は左の列のあとに右の列をつなぐ順番です。

`h(i) = floor((a*i+b)/m)` とすると、最初に Y を h(0) 回並べ、
各 i = 0, ..., n−1 で X を一回、次に Y を h(i+1)−h(i) 回並べます。
`n == 0` でも最初の Y は含めます。例えば `n=3,m=3,a=2,b=2`
なら、集約する列は `XYXYX` です。

各 X / Y を状態遷移行列にすれば、床関数の差に応じて切り替わる
遷移列の合成を求められます。床関数の差が 0/1 の場合は、
Beatty 型の間隔で出現するイベントを含む列としても使えます。
通常の床和 $\sum_{i=0}^{n-1} h(i)$ は、水平移動前の高さの和として得られる。各部分の横幅・高さ・面積をまとめ、結合時に「左の高さ × 右の横幅」を足す。

## 計算量

商で決まる一様なステップをまとめ、残りを縦横入れ替えて再帰します。
分母はユークリッド互除法と同様に減少し、連続する同じ要素は
二分累乗で処理します。整数引数の最大値を U とすると、
各再帰で生じる末尾の水平移動回数と、次の再帰の先頭の垂直移動回数は、
ユークリッド互除法のその段の商に比例します。段ごとの商の積は初期分母以下なので、
各二分累乗の演算回数を合計すると `op` の呼び出しは $O(1+\log U)$ 回（$U=\max(n,m,a,b)\ge1$）。これは集約演算の回数で、文字列を実体化するサンプルは出力長に比例する時間・領域も必要。
同じ要素の二分累乗に使う一時領域は定数個、再帰全体の
補助領域は $O(1+\log m)$ 個の集約値です。
経路計算には GCC / Clang の符号なし 128 bit 整数を使います。
集約値自体の演算・表現範囲は `op` の実装に従います。
