---
title: 区間に全種類の部分列がそろう最大長
documentation_of: ../../daily/string/SubsequenceUniversalityIndex.hpp
---

## 問題

バイト列と空でないアルファベットに対して、照会区間に、許された記号で作る長さ $K$ の全語が部分列として現れる最大の $K$ を求める。

## API

- `eez::daily::SubsequenceUniversalityIndex(text,alphabet)`：アルファベットの重複は無視し、空なら例外。テキストには集合外のバイトも使える。
- `query(l,r)`：半開区間の最大長。 `witness(l,r)`：長さ $K+1$ で現れない語を1つ返す。欠けた語の中で辞書順最小とは限らない。

~~~cpp
#include "daily/string/SubsequenceUniversalityIndex.hpp"
#include <cassert>
int main() {
    const eez::daily::SubsequenceUniversalityIndex index("abxabba", "ab");
    assert(index.query(0, 7) == 3);
    assert(index.witness(0, 7).size() == 4);
}
~~~

## 計算量

テキスト長 $N$、アルファベット入力長 $A$ として、構築は時間・空間 $O((N+1)(1+\log(N+1))+A+256)$ 以下。
長さの照会は $O(1+\log(N+1))$。証明用の語の出力は $O(K+T+256)$、$T$ は最後の全種類ブロックより右に残った長さ。
