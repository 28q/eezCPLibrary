---
title: 下降数ごとの順列数 (Eulerian 数)
documentation_of: ../../daily/math/EulerianNumbers.hpp
---

## 問題

順列の長さ $$n$$ が与えられる。隣接する値が減少する位置の個数がちょうど $$k$$ の順列を、すべての $$k$$ について数える。

## API

`eulerian_numbers<T>(n), eulerian_numbers_fast<F>(n,multiply)`

添字 $$k$$ が下降回数。$$n>0$$ の場合に $$k=0,\ldots,n-1$$、空順列だけは $$[1]$$ を返す。
漸化式版は加算・乗算だけを使い、除算しない。$n=0$ ではどちらも畳み込みや逆元計算を行わない。
畳み込み版は $n>0$ について $(n+1)!$ が単元となる係数型と、通常の多項式積を返す関数を渡す。
素数法 $p$ なら $n+1<p$ が必要。畳み込み自体にも使用する実装の長さ上限が適用される。
$$M(n)$$ は長さ $$n$$ 程度の畳み込みにかかる時間。

## 計算量

漸化式版は時間 $$O(n^2)$$、畳み込み版は $$O(n\log n+M(n))$$。追加領域は漸化式版 $O(n)$、畳み込み版 $O(n)$ に畳み込みの作業領域を加えたもの。

## 使用例

~~~cpp
#include "daily/math/EulerianNumbers.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const auto a=eez::daily::eulerian_numbers<long long>(4);
    assert(a==std::vector<long long>({1,11,11,1}));
}
~~~
