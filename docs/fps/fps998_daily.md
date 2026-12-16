---
title: FPS 逆元と線形漸化式（daily）
documentation_of: ../../daily/fps/fps998.hpp
---

## API

名前空間は `eez::daily::fps998` です。

`linear_recurrence(initial,c,k)` は第 k 項（0 始まり）を返します。
`initial` と `c` は同じ正の長さ d とし、`c[0]` を直前の項に掛けます。
例えば初期値 0,1 と係数 1,1 で第 10 項は 55 です。

`inv(f,n)` は f の逆数の先頭 n 項を返します。n が正なら定数項は非零にしてください。
法は 998244353。n は 2²² 以下、漸化式を展開する場合は d < 2²² です。

## 計算量

第 k 項は k < d なら O(1)、それ以外は O(d log d log k) 時間、O(d) 領域です。
逆元は O(n log n) 時間、O(n) 領域です。
