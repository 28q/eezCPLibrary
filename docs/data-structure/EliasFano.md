---
title: Elias–Fano による単調整数列の圧縮と探索
documentation_of: ../../daily/data-structure/EliasFano.hpp
---

非減少な符号なし64ビット整数列に対し、値を圧縮して保持し、指定位置の値・下限・上限・前後の値を求める。

## API

- `EliasFano(values)`：非減少な `uint64_t` 列を構築する。符号なし64ビットの全域・空列・重複に対応。
- `at(i)`：$0$ 始まりの添字の値。`lower_bound(x)` / `upper_bound(x)`：位置を返す。該当しなければ列長。
- `count(x)`：$x$ と同じ値の個数。`predecessor(x)` / `successor(x)`：それぞれ $x$ 以下の最大／$x$ 以上の最小。なければ `nullopt`。
- `packed_low_bits()` / `unary_high_bits()`：ディレクトリ・丸めを除いた下位・上位のビット数。

## 計算量

要素数 $N>0$、値幅 $U=\max A-\min A$。構築 $O(N)$、取得・照会 $O(\log N)$（$N\ge 2$）。
ビット列とディレクトリの合計は $O(N(1+\log(1+U/N)))$ ビット（固定64ビット環境）。
