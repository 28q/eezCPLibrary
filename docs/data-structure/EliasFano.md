---
title: Elias–Fano による単調整数列の圧縮と探索
documentation_of: ../../daily/data-structure/EliasFano.hpp
---

非減少な符号なし64ビット整数列に対し、値を圧縮して保持し、指定位置の値・下限・上限・前後の値を求める。

## API

- `EliasFano(values)`：非減少な `uint64_t` 列を構築する。符号なし64ビットの全域・空列・重複に対応。非減少でない入力は `std::invalid_argument`。
- `at(i)`：0 始まりの添字の値。範囲外は `std::out_of_range`。`lower_bound(x)` / `upper_bound(x)`：$x$ 以上の最初の位置 / $x$ より大きい最初の位置。該当しなければ `size()`。
- `count(x)`：$x$ と同じ値の個数。`predecessor(x)` / `successor(x)`：それぞれ $x$ 以下の最大／$x$ 以上の最小。なければ `nullopt`。
- `packed_low_bits()` / `unary_high_bits()`：ディレクトリ・ワードへの丸めを除く論理ビット数の内訳。実メモリ量とは異なる。空列では両方 0。

## 計算量

要素数 $N>0$、値幅 $U=\max A-\min A$。構築 $O(N)$、取得・照会 $O(\log(N+1))$。上位バケットの境界を select で求め、そのバケット内の下位ビットを二分探索する。
ビット列とディレクトリの合計は $O(N(1+\log(1+U/N)))$ ビット（固定64ビット環境）。
