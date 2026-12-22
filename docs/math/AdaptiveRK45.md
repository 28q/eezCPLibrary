---
title: 常微分方程式の適応刻み数値解
documentation_of: ../../daily/math/AdaptiveRK45.hpp
---

## 問題

ベクトル値の常微分方程式と初期状態に対して、指定時刻の状態を Dormand–Prince の埋め込み公式で近似する。

## API

`adaptive_rk45(f, start, end, state, options)`:
有限な初期・終了時刻と `std::vector<long double>` の初期状態を値渡しで受け取る。
逆向きの積分も可能。同時刻なら関数を評価せず初期状態を返す。

- `f(t,state,derivative)` は `std::span<const long double>` の状態を受け取り、同じ長さの `std::span<long double>` に微分を全て書き込む。未書き込みの成分も非有限値として扱う。
- `RK45Options` の `initial_step` と `abs_tol` は正かつ有限、`rel_tol` は $[0,1]$。`max_attempts` は受理と棄却の両方を含む上限。0でも指定でき、開始・終了時刻が違えば更新なしで `attempt_limit`。
- RK45Solution の time と state は最後に受理した時刻と状態。evaluations、accepted、rejected も返す。
- `status` は `RK45Status::reached_end`（終了時刻に到達）、`attempt_limit`（試行上限）、`step_underflow`（時刻が進まない、または時刻差が非有限）、`nonfinite`（段階状態・微分・誤差推定が非有限）。途中で異常停止した試行は `accepted`, `rejected` のどちらにも加えず、呼んだ関数評価は `evaluations` に含む。非有限な初期値・不正な設定は `std::invalid_argument`。

各成分の局所誤差推定を $$\mathrm{abs\_tol}+\mathrm{rel\_tol}\max(|y_\mathrm{old}|,|y_\mathrm{new}|)$$
で割り、その最大値で刻みを受理する。大域誤差は保証しない。
滑らかな非剛性の方程式向け。イベント検出や不連続での自動分割はしない。

## 計算量

状態次元を $D$、試行回数を $I$ とすると、関数評価は最大 $7I$ 回。
初期化と各試行の付帯処理はそれぞれ $O(D)$、空間は $O(D)$。コールバック内部の時間・領域は別。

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
