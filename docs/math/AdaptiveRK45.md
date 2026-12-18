---
title: 常微分方程式の適応刻み数値解
documentation_of: ../../daily/math/AdaptiveRK45.hpp
---

## 問題

ベクトル値の常微分方程式と初期状態に対して、指定時刻の状態を Dormand–Prince の埋め込み公式で近似する。

## API

`adaptive_rk45(f, start, end, state, options)`:
有限な初期・終了時刻と long double の初期ベクトルを受け取る。
逆向きの積分も可能。同時刻なら関数を評価せず初期状態を返す。

- f(t, state, derivative) は読み取り専用の状態 span を受け取り、微分の span 全体に書き込む。
- RK45Options では正の initial_step、正の abs_tol、\\([0,1]\\) の rel_tol、最大試行回数 max_attempts を指定する。
- RK45Solution の time と state は最後に受理した時刻と状態。evaluations、accepted、rejected も返す。
- status は reached_end、attempt_limit、step_underflow、nonfinite。
  非有限な段階値・微分値などで停止する場合も最後に受理した状態は残す。
  不正な初期状態・引数では std::invalid_argument。

各成分の局所誤差推定を \\(\mathrm{abs\_tol}+\mathrm{rel\_tol}\max(|y_\mathrm{old}|,|y_\mathrm{new}|)\\)
で割り、その最大値で刻みを受理する。大域誤差は保証しない。
滑らかな非剛性の方程式向け。イベント検出や不連続での自動分割はしない。

## 計算量

状態次元を \\(D\\)、試行回数を \\(I\\) とすると、関数評価は最大 \\(7I\\) 回。
付帯処理は \\(O(D+ID)\\)、空間は \\(O(D)\\)。

## 使用例

~~~cpp
#include "daily/math/AdaptiveRK45.hpp"
#include <cassert>
#include <cmath>
int main() {
    using namespace eez::daily;
    const auto solution=adaptive_rk45([](long double,std::span<const long double> y,
                                         std::span<long double> dy){dy[0]=y[0];},0,1,{1});
    assert(solution.status==RK45Status::reached_end);
    assert(std::abs(solution.state[0]-std::exp(1.L))<1e-7L);
}
~~~
