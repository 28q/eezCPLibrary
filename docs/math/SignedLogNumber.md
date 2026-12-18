---
title: 符号付き対数スケールの数
documentation_of: ../../daily/math/SignedLogNumber.hpp
---

## 問題

桁の大きく異なる重みや極小確率に対して、通常の浮動小数点値へ戻さず四則演算を行う。
符号の異なる重みの和も扱い、非負重み列から確率分布を得る。

## API

- `SignedLogNumber(value)`: 有限の long double から構築する。デフォルトはゼロ。
  `from_log(sign, log_abs)` では符号 −1・0・1 と絶対値の自然対数を渡す。
  符号 0 または対数 −∞ はゼロとして扱う。NaN、対数 +∞、不正な符号は std::invalid_argument。
- `sign()` / `log_abs()` / `value()`: 符号、絶対値の対数、通常の長倍精度値への変換。
  ゼロの対数は −∞。value() に変換したときだけ、普通の桁範囲によりゼロや無限大になりうる。
- 四則演算、符号反転、大小比較、`power(int64_t)` に対応する。
  ゼロ除算・ゼロの負のべきは std::domain_error。対数自体が表現範囲を超える演算は std::overflow_error。
- `normalize_log_weights(weights)`: 非負の重みを普通の確率値の列に変換する。
  負の重みは std::invalid_argument、空列・全ゼロは std::domain_error。

加減算は log1p・expm1 を使い、桁差や相殺で精度を失いにくくする。
厳密演算ではなく、対数が同じ値に丸められた異符号の二項は区別できない。

## 計算量

各値の演算は時間・空間ともに \\(O(1)\\)。
確率値への正規化は \\(O(N)\\) 時間・空間。
非負重みの最大対数を全項から引くため、巨大な普通の値や普通の総和を計算しない。

## 使用例

~~~cpp
#include "daily/math/SignedLogNumber.hpp"
#include <cassert>
#include <cmath>
int main() {
    using eez::daily::SignedLogNumber;
    const auto a=SignedLogNumber::from_log(1,-20000);
    const auto b=SignedLogNumber::from_log(1,-20000-std::log(2.L));
    const auto result=a-b;
    assert(result.sign()==1);
    assert(std::abs((result/a).value()-0.5L)<1e-12L);
}
~~~
