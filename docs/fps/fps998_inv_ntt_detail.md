---
title: fast FPS 逆元の内部変換カーネル
documentation_of: ../../fast/fps/detail/fps998_inv_ntt.hpp
---

## API

`eez::fps998::detail::inv_ntt` は [fast FPS の逆元](https://28q.github.io/eezCPLibrary/fast/fps/fps998.hpp.html)
が使う内部の変換カーネル。作業領域、変換長、係数の内部表現に前提があり、
任意の係数列を渡せる公開 API ではない。

逆元は `eez::fps998::inv` または `inv_to`、独立した畳み込みは
[fast NTT](https://28q.github.io/eezCPLibrary/fast/convolution/ntt998.hpp.html) の公開 API を使う。

## 計算量

この内部ヘッダに独立した照会の計算量は定義しない。逆元全体では結果長 $$n\ge2$$ に対して
時間 $$O(n\log n)$$、領域 $$O(n)$$。CPU 条件も逆元の公開ページと同じ。
