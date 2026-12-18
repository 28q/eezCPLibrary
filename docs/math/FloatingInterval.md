---
title: 外側丸め区間演算
documentation_of: ../../daily/math/FloatingInterval.hpp
---

## 問題

実数の真値を含む上下界の区間に対して、四則演算や平方根の真値を引き続き含む区間を求める。
丸め誤差込みで符号が確定するか、結果の範囲が指定範囲内にあるかを判定できる。

## API

- `FloatingInterval<F>(point)` / `FloatingInterval<F>(lo,hi)`: 浮動小数点型 F の点または区間。
  下端に $-\infty$、上端に $+\infty$ を指定すると片側無限区間になる。無限大自体は区間の点ではない。
  点コンストラクタには有限値を渡す。不正な順序、NaN および無限大の1点指定は `std::invalid_argument`。
  entire() は全実数、lower()/upper() は端点、contains(x) は有限の値の包含判定。
- `+` / `-` / `*` / `/`: 区間同士の演算、単項 −。
  ゼロを含む区間による除算、およびその区間の reciprocal() は std::domain_error。
- `square()` / `square_root()`: 平方と非負区間の平方根。平方は x*x と異なり同じ値の二乗を扱う。
  平方根は負の値を含む区間を受け取ると std::domain_error。
- `hull(a,b)` / `intersection(a,b)`: 最小の包含区間と共通部分。共通部分がなければ `std::nullopt`。
  メンバー関数ではなく、修飾なしの `intersection(a,b)` のように呼び出す。閉区間なので端点の接触は1点の共通部分になる。

## 前提と精度

IEEE 754 で基本演算と平方根が正しく丸められ、非正規化数を失わない環境を前提にする。
fast-math 等で無限大や丸めの扱いを変えないこと。
各端点は必要に応じて nextafter で外向きに広げる。
丸めモードは変更しないが、浮動小数点例外フラグは立つ場合がある。

結果は真値を含むが、最も狭い区間とは限らない。有限な入力でも、結果が表現可能な範囲を超えると端点が無限大になり得る。同じ未知数に由来する二つの区間を一般の二項演算に
渡した場合、依存関係は追跡しない。最初の点入力は格納済みの浮動小数点値であり、
十進入力の変換前にさかのぼって誤差を推定する機能はない。

## 計算量

各操作は時間・補助空間ともに \\(O(1)\\)。

## 使用例

~~~cpp
#include "daily/math/FloatingInterval.hpp"
#include <cassert>
int main() {
    using I=eez::daily::FloatingInterval<>;
    auto r=(I(1e16)+I(1.0))-I(1e16);
    assert(r.contains(1.0));
    auto square=I(-1.0,2.0).square();
    assert(square.lower()==0.0&&square.contains(4.0));
}
~~~
