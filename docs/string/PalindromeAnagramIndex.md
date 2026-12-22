---
title: 並べ替えて回文になる区間の個数と最長区間
documentation_of: ../../daily/string/PalindromeAnagramIndex.hpp
---

## 問題

固定列に対して、並べ替えると回文になる非空の連続部分列を数え、最長のものを求める。また、指定区間を並べ替え可能な回文の多重集合にするための最小置換数を求める。

## API

- `PalindromeAnagramIndex(s,less={})`：列を渡す。`less` は狭義弱順序。比較の両方向が偽なら同値。クラスが65種類以上ある入力は `std::invalid_argument`。
- `odd_count(l,r)`：$[l,r)$ 内で奇数回出現する値の種類数。`minimum_changes(l,r)`：文字を1個ずつ別の値に置き換えてから並べ替えると回文になる最小置換数。$$\lfloor\texttt{odd\_count}(l,r)/2\rfloor$$ を返す。両照会とも空区間の結果は $0$、不正範囲は `std::out_of_range`。
- `rearrangeable()`：回文に並べ替えられる全非空区間の `count,longest`。`all_even()`：すべての値の出現回数が偶数の区間に限った結果。同値の内容でも位置が違えば別に数える。
- `longest` は半開区間。同じ長さなら左端が最小。候補がなければ `nullopt`。区間数の上界 $N(N+1)/2$ が符号なし64ビットに収まらない入力は `std::length_error`。

~~~cpp
#include "daily/string/PalindromeAnagramIndex.hpp"
#include <cassert>
#include <string_view>
int main() {
    const eez::daily::PalindromeAnagramIndex index(std::string_view("aba"));
    assert(index.rearrangeable().count==4 && index.all_even().count==0);
    assert(index.minimum_changes(0,2)==1);
}
~~~

## 計算量

列長 $N$、種類数 $\sigma$ として、構築は $\sigma\ge2$ で $O(N\log\sigma)$、1種類なら $O(N)$。領域は $O(N)$、区間照会は $O(1)$。
全区間の集計はハッシュ表を使い、平均で `all_even` が $O(N)$、`rearrangeable` が $O(N\sigma)$、追加領域 $O(N)$。空列なら定数時間・領域。

奇数回出現する値をビット集合で表す。接頭辞のビット集合が一致するか、1ビットだけ違うと、区間を回文に並べ替えられる。
