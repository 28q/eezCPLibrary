---
title: 64 ビット整数で保持する厳密な有理数
documentation_of: ../../daily/math/Rational64.hpp
---

## 問題

整数の分子・分母で与えられる有理数に対して、
約分した表現を保持したまま四則演算と大小比較を厳密に行う。
途中の交差積が 64 ビットを超えても、結果を約分して表現できれば求める。

## API

- `Rational64(numerator,denominator=1)`: 64 ビット以下の整数型から構築する。
  分母が負なら符号を分子に移して約分する。分母ゼロは `std::invalid_argument`。
  約分後の分子が `int64_t` に収まらない場合は構築でも `std::overflow_error`。
  デフォルト構築は \\(0/1\\)。
- `numerator()` / `denominator()`: 約分後の int64_t の分子と正の uint64_t の分母。
- `+` / `-` / `*` / `/`: 四則演算。単項の符号反転・複合代入・比較にも対応する。
  約分後に型の範囲を超えた場合は std::overflow_error、ゼロ除算は `std::domain_error`。たとえば `INT64_MIN/1` は保持できるが、その単項符号反転は保持できない。

任意精度型ではない。各演算後の値が保持範囲を超える場合、後続の演算で小さくなる予定でも例外を投げる。
ゼロは \\(0/1\\) に正規化する。

## 計算量

比較は固定回数の 64 ビット演算、各四則演算は最大公約数と二語の除算を使う。
ワード幅を \\(W=64\\) とすると \\(O(W)\\) ワード演算、補助空間 \\(O(1)\\)。
加減算では二つの分母の最大公約数を先に使い、乗除算では分子・分母を交差約分する。
交差積と符号付き和は 64 ビット二語で保持し、結果を約分してから範囲を検査する。

## 使用例

~~~cpp
#include "daily/math/Rational64.hpp"
#include <cassert>
int main() {
    using eez::daily::Rational64;
    constexpr Rational64 a(2,3),b(-5,7);
    static_assert(a+b==Rational64(-1,21));
    assert((a/b).numerator()==-14&&(a/b).denominator()==15);
}
~~~
