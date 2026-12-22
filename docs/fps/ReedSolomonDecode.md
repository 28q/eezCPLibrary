---
title: 誤りを含む標本点からの多項式復元
documentation_of: ../../daily/fps/ReedSolomonDecode.hpp
---

## 問題

相異なる点での値の組が与えられる。最大 $$e$$ 件の誤りを許し、次数が $$k$$ 未満の多項式を復元する。

## API

`eez::daily::reed_solomon_decode<F>(x,y,k,e)`

`x,y` は長さ $$n$$ の `std::span<const F>`。相異なる評価点、$$k\ge1$$、$$n\ge k+2e$$ が必要で、次元違反・重複点は `std::invalid_argument`。密行列の大きさが型の上限を超えれば `std::length_error`。係数は厳密な体上で演算する。
復元できた場合は長さ $$k$$ の低次順係数 `coefficients`（末尾の0も含む）と、不一致の入力番号を0始まり昇順に並べた `errors`。実際の不一致数は $$e$$ 未満でもよい。指定半径で多項式がなければ `std::nullopt`。不正な入力とは区別する。
条件下の解は一意。高次・多数の標本には密な行列の負荷が大きい。生の整数に対する浮動小数点補間の代用ではない。

## 計算量

重複検査に $$O(n^2)$$ 回の等値比較。復元は $$O(n(k+2e)^2)$$ 回の体演算、領域 $$O(n(k+2e))$$。評価点の型に順序が不要な代わり、重複は全組比較する。

## 使用例

~~~cpp
#include "daily/fps/ReedSolomonDecode.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
#include <vector>
int main() {
    using F=eez::daily::ModInt<101>;
    const std::vector<F> x{0,1,2,3}, y{1,3,99,7};
    const auto p=eez::daily::reed_solomon_decode<F>(x,y,2,1).value();
    assert(p.coefficients==std::vector<F>({1,2}) && p.errors==std::vector<std::size_t>({2}));
}
~~~
