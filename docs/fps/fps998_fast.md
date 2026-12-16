---
title: FPS 逆元（fast）
documentation_of: ../../fast/fps/fps998.hpp
---

## API

名前空間は `eez::fps998` です。

`inv(f,n)` は積が 1 と一致するような逆数を低次から n 項返します。
例えば `1−x` の逆数は全項が 1 です。法は 998244353、n は 2²⁵ 以下で、
n が正なら f の定数項は非零にしてください。
出力先を用意できるときは `inv_to(f,out,ws)` で `workspace` を再利用できます。

## 計算量

O(n log n) 時間、O(n) 領域です。
