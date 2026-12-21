---
title: 区間に全種類の部分列がそろう最大長
documentation_of: ../../daily/string/SubsequenceUniversalityIndex.hpp
---

## 問題

バイト列と空でないアルファベットに対して、照会区間に、許された記号で作る長さ $K$ の全語が部分列として現れる最大の $K$ を求める。

## API

- `eez::daily::SubsequenceUniversalityIndex(text,alphabet)`：アルファベットの重複は無視し、空なら `std::invalid_argument`。テキストは構築時にコピーする。テキストには集合外のバイトも使える。
- `query(l,r)`：0-indexed 半開区間の最大長。`witness(l,r)`：長さ $K+1$ の、現れない最短語を1つ返す。空区間なら長さ1の語を返す。両照会とも不正な区間は `std::out_of_range`。欠けた語の中で辞書順最小とは限らない。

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

テキスト長 $N$、アルファベット入力長 $A$、重複除去後の記号数 $\sigma$ とする。$B=1+\lfloor\log_2(1+N/\sigma)\rfloor$ とおくと、構築は時間 $O(NB+A)$、領域 $O(NB)$。空テキストではアルファベットの走査に $O(A)$ 時間、追加領域は定数。
長さの照会は $O(B)$。証明用の語の出力は $O(K+T)$、$T$ は最後の全種類ブロックより右に残った長さ。$K=T=0$ では定数時間。
