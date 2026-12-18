---
title: 非隣接な符号付き二進展開
documentation_of: ../../daily/math/NonAdjacentForm.hpp
---

## 問題

符号なし整数 \(n\) と窓幅 \(w\) が与えられる。非零の符号付き奇数桁が少なくとも \(w\) 位置離れた二進展開を求める。

## API

`non_adjacent_form(n[,width])`

\(2\le w\le64\)。昇順の `bit,digit` を返す。0 のときは空列。
各成分の絶対値は \(2^{w-1}\) 未満の奇数。窓幅 2 では通常の NAF。
最上位にビット 64 が現れる場合がある。再合成を符号なし 64 ビットのシフトでそのまま行わない。

## 計算量

時間 \(O(\log(n+2))\)、出力を除く領域 \(O(1)\)。

## 使用例

~~~cpp
#include "daily/math/NonAdjacentForm.hpp"
#include <cassert>
#include <vector>
int main() {
    const auto s=eez::daily::non_adjacent_form(15);
    assert(s.size()==2 && s[0].bit==0 && s[0].digit==-1 && s[1].bit==4 && s[1].digit==1);
}
~~~
