---
title: 任意環の Karatsuba 畳み込み
documentation_of: ../../daily/convolution/RingKaratsuba.hpp
---

## 問題

係数列 $$a,b$$ が与えられる。積の順序を $$a_i b_j$$ に固定した多項式積の係数を求める。

## API

`ring_karatsuba<R>(a,b[,zero])`：長さ $$\lvert a\rvert+\lvert b\rvert-1$$ の係数列（低次から）を返す。末尾の零も残る。

`zero` は加法単位元（省略時は `R{0}`）。加算・減算・乗算が可能な環を使う。乗法の可換性・除算は不要。中間値の安全な整数幅は呼出側で選ぶ。
$$S$$ は短い側、$$M$$ は長い側の長さ。片方が空なら空列を返す。
短い側が32項以下なら二重ループを使う。長い側を分割したときも積の順は $$a_i b_j$$ のまま。NTT を使える大規模入力への置き換えではない。

## 計算量

環演算 $$O(M S^{\log_2 3-1})$$、出力を除く領域 $$O(S)$$

## 使用例

~~~cpp
#include "daily/convolution/RingKaratsuba.hpp"
#include <cassert>
int main() {
    const std::vector<long long> a{1,2,1}, b{1,1};
    const std::vector<long long> expected{1,3,3,1};
    assert(eez::daily::ring_karatsuba<long long>(a,b)==expected);
}
~~~
