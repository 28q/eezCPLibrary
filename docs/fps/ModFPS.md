---
title: 任意の 32 ビット固定法での形式的冪級数
documentation_of: ../../daily/fps/ModFPS.hpp
---

## 問題

法 1000000007 など、998244353 以外で多項式の積や FPS の演算を行う。
畳み込み関数を呼び出し側で用意せずに、通常の FPS と同じ書き方で精度を指定できる。

## API

- `eez::daily::ModFPS<M>` は係数型が `eez::daily::ModInt<M>` の FPS。M は 2 以上 $2^{32}-1$ 以下のコンパイル時定数。係数の整数値は `.value()` で取得する。
- `f*g, f.mul(g,n), f.inv(n), f.log(n), f.exp(n), f.pow(k,n), f.div(g,n), f.nth(g,k)` などの仕様は FPS と共通。
- 積は合成数法でも利用可能。除算を行う演算では、逆元を取る係数や整数が法と互いに素である必要がある。たとえば法 12 で定数項 5 の逆数は計算できるが、定数項 6 の逆数は存在しない。
- 平方根は先頭係数の根を optional で返す関数を `sqrt(n,choose)` に渡す。十進文字列の巨大指数と根の自動選択は標準の fps998 版のみ。

## 計算量

積・逆元・指数・対数は長さ n に対し $O(n\\log n)$ 時間、$O(n)$ 追加領域。各畳み込みの全長は $2^{23}$ 以下。
法によって畳み込みに使う NTT の回数が異なる。

## 使用例

~~~cpp
#include "daily/fps/ModFPS.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModFPS<1000000007>;
    F f{1,2,3};
    assert(f.log(8).exp(8)==f.pre(8));
    auto g=F{1}.div(F{1,-1,-1},10);
    assert(g[9].value()==55);
}
~~~
