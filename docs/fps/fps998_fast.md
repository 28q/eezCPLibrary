---
title: FPS 逆元（fast）
documentation_of: ../../fast/fps/fps998.hpp
---

法 $998244353$ の係数列 $f$ と打ち切り長 $n$ に対して、$f(x)g(x)\equiv1\pmod{x^n}$ となる逆級数 $g$ の先頭 $n$ 項を求める。

## API

名前空間は `eez::fps998`。係数は `mint`。

- `inv(f,n)`：低次から $n$ 個の係数を `std::vector<mint>` で返す。`inv(f)` では $$n=\lvert f\rvert$$。入力にない高次係数は0とする。
- `inv_to(f,out,ws)`：借りた作業領域 `workspace` を使い、長さ `out.size()` の結果を書き込む。入力と出力は重ねない。
  `inv(f,n,ws)` でも作業領域を再利用できる。`ws.reserve(n)` は作業領域を必要に応じて2冪まで予約する。
- 結果長0なら何もしない。結果長が正なら空の入力や定数項0に `invalid_argument`。結果長の上限は $2^{25}$ で、超過には `length_error`。

[fast の NTT](https://28q.github.io/eezCPLibrary/fast/convolution/ntt998.hpp.html) と同じCPU・ビルド条件が必要。命令セットに対応しない場合は `daily/fps/fps998.hpp` を使う。

## 計算量

逆元の結果長 $n\ge2$ では時間 $O(n\log n)$、領域 $O(n)$。$n\le1$ はいずれも定数。
先頭64項までは係数ごとの漸化式を使い、それより先を変換でまとめて計算する。

~~~cpp
#include "fast/fps/fps998.hpp"
#include <cassert>
int main() {
    using namespace eez::fps998;
    const mint f[]{1, -1};
    workspace ws;
    poly g(90);
    inv_to(f, g, ws);
    assert((g == poly(90, mint{1})));
}
~~~
