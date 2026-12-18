---
title: 長方形内の一次不定方程式
documentation_of: ../../daily/math/LinearDiophantineBox.hpp
---

整数の閉長方形と一次方程式 $ax+by=c$ に対して、範囲内の格子点解の個数と辞書順の $k$ 番目を求める。

## API

- `LinearDiophantineBox(a,b,c,lx,rx,ly,ry)`：$l_x\le x\le r_x$、$l_y\le y\le r_y$ を使う。閉区間。
- `count()`：全解の個数。`kth(k)`：0始まりで $x$、次に $y$ の昇順。範囲外なら `std::nullopt`。
- $|a|,|b|$ と長方形の全端点は $10^9$ 以下。$c$ は符号付き64ビット全域。両係数が零の場合も扱う。

## 計算量

$U=2+\max(|a|,|b|)$ として、構築は $O(\log U)$、呼び出しは $O(1)$、追加領域は $O(1)$。拡張ユークリッド互除法の解から1変数の整数区間を切り出す。

~~~cpp
#include "daily/math/LinearDiophantineBox.hpp"
#include <cassert>
int main() {
    eez::daily::LinearDiophantineBox s(2,3,12,0,10,0,10);
    assert(s.count()==3 && s.kth(1)->first==3 && s.kth(1)->second==2);
}
~~~
