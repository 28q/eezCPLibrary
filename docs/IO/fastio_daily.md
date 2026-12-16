---
title: バッファ付き入出力（daily）
documentation_of: ../../daily/io/fastio.hpp
---

## API

名前空間は `eez::daily` です。

`fastio io;` で用意し、`io.read(n, s)` の成否を確認してから処理します。
`io.print(n, s)` は空白区切りで 1 行出力します。整数と文字列のバッチ入出力向けです。

## 計算量

L バイトの読み書きで合計 O(L) 時間。入出力バッファは固定長で、文字列の格納領域は別です。
