---
title: 非隣接な符号付き二進展開
documentation_of: ../../daily/math/NonAdjacentForm.hpp
---

## 問題

符号なし整数 $$n$$ と窓幅 $$w$$ が与えられる。非零の符号付き奇数桁が少なくとも $$w$$ 位置離れた二進展開を求める。

## API

`non_adjacent_form(n[,width])`

`n` は `uint64_t`、`width` の既定値は2。$2\le w\le64$ の範囲外は、$n=0$ でも `std::invalid_argument`。
ビット位置 `bit` の昇順で非零の項 `SignedBinaryDigit{bit,digit}` を返し、和 $\sum \mathrm{digit}\cdot 2^{\mathrm{bit}}$ が $n$ になる。
`digit` の型は `int64_t`。$n=0$ の展開は空列。
各成分の絶対値は $$2^{w-1}$$ 未満の奇数。窓幅 2 では通常の NAF。
最上位にビット64が現れる場合がある（例：$2^{64}-1=-1+2^{64}$）。
再合成にはビット64と負の項を表せる型を使う。符号なし64ビットを64以上シフトする式や、負の項を直接左シフトする式にはしない。

## 計算量

時間 $$O(\log(n+2))$$、出力を除く領域 $$O(1)$$。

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
