---
title: 998244353 の畳み込み（daily）
documentation_of: ../../daily/convolution/ntt998.hpp
---

## API

名前空間は `eez::daily::ntt998` です。

`convolution_mod(a,b)` は整数列、`convolution(a,b)` は専用の `mint` 列を受け取ります。
例えば `[1,2]` と `[3,4]` の積は `[3,10,8]`。同じ列同士なら `square(a)` を使えます。
片方が空なら結果も空です。結果長は最大 2²³ です。

## 計算量

結果長 L に対して O(L log L) 時間、O(L) 領域です。
