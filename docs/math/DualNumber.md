---
title: 双対数による前向き自動微分
documentation_of: ../../daily/math/DualNumber.hpp
---

## 問題

複数の入力に依存する微分可能な式に対して、入力を指定したときの式の値と偏微分を、
式の計算と同時に求める。有限差分の刻み幅を選ぶ必要はない。

## API

- `DualNumber<T,N=1>(value, gradient={})`:
  値と \\(N\\) 個の方向微分を持つ型。勾配省略時は定数。
  `variable(value,direction=0)` は指定成分が 1 の変数を作る。
- `value()` / `gradient()`: 値と方向微分の配列を返す。
- `+` / `-` / `*` / `/`: 和・差・積・商の微分規則を適用する。
  分母は T 上で逆元を持つこと。
- `integer_power(x,k)`: 整数べき。符号付き指数は int64_t、符号なし指数は uint64_t まで。
  負の指数には逆元が必要。符号なし版は除算のない可換環にも使える。
- T が浮動小数点の場合、sin, cos, tan, exp, expm1, log, log1p, sqrt を
  引数依存の名前探索で非修飾名として呼び出せる。

T のゼロ・単位元と各演算を使う。浮動小数点では領域外の入力、非有限値、丸めを自動で補正しない。
分岐を通る式では実際に選ばれた枝の微分だけを計算する。非微分点を判定する API ではない。

## 計算量

各四則演算・初等関数は \\(O(N+1)\\) 時間と空間。
整数べきは \\(O((N+1)(1+\log(|k|+1)))\\) 時間。
値と固定長の微分ベクトルを伝播するため、別の計算グラフは保存しない。

## 使用例

~~~cpp
#include "daily/math/DualNumber.hpp"
#include <cassert>
int main() {
    using D=eez::daily::DualNumber<double,2>;
    const auto x=D::variable(3,0),y=D::variable(2,1);
    const auto f=x*x*y+1;
    assert(f.value()==19&&f.gradient()[0]==12&&f.gradient()[1]==9);
}
~~~
