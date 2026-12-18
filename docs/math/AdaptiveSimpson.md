---
title: 適応 Simpson 法による数値積分
documentation_of: //daily/math/AdaptiveSimpson.hpp
---

## 問題

関数 \(f\)、端点 \(a,b\) と許容誤差が与えられる。定積分 \(\int_a^b f(x)\,dx\) の近似値を求める。

## API

`adaptive_simpson(f,a,b,eps,budget,depth)`

`value`、Richardson 差からの `estimated_error`、評価回数 `evaluations`、収束フラグ `converged` を返す。
上限までに局所判定を通過できなければ `converged=false`。細分不能・評価回数の不足で未確認の区間があれば誤差推定を無限大とする。
滑らかで端点を含む評価が有限な関数向け。推定値は誤差の上界ではなく、狭いピークや振動を見逃しうる。既知の不連続点では呼出側で分割する。
反転区間では符号を反転し、長さ 0 なら評価しない。

## 計算量

関数評価 \(E\) 回と追加時間 \(O(E)\)、メモリ \(O(D+1)\)（\(D\) は深さ）。

## 使用例

~~~cpp
#include "daily/math/AdaptiveSimpson.hpp"
#include <cassert>
#include <cmath>
int main() {
    const auto r = eez::daily::adaptive_simpson([](long double x) { return x*x; },0,1,1e-12L);
    assert(r.converged && std::abs(r.value - 1.0L/3) < 1e-12L);
}
~~~
