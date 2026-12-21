---
title: Elias–Fano による単調整数列の圧縮と探索
documentation_of: ../../daily/data-structure/EliasFano.hpp
---

非減少な符号なし64ビット整数列に対し、値を圧縮して保持し、指定位置の値・下限・上限・前後の値を求める。

## API

- `EliasFano(values)`：非減少な `uint64_t` 列を構築する。符号なし64ビットの全域・空列・重複に対応。非減少でない入力は `std::invalid_argument`。入力はコピーせず圧縮表現へ変換するので、構築後に元の列の保持は不要。`size()` は要素数。
- `at(i)`：0 始まりの添字の値。範囲外は `std::out_of_range`。`lower_bound(x)` / `upper_bound(x)`：$x$ 以上の最初の位置 / $x$ より大きい最初の位置。該当しなければ `size()`。
- `count(x)`：$x$ と同じ値の個数。`predecessor(x)` / `successor(x)`：それぞれ $x$ 以下の最大／$x$ 以上の最小。なければ `nullopt`。
- `packed_low_bits()` / `unary_high_bits()`：ディレクトリ・ワードへの丸めを除く論理ビット数の内訳。実メモリ量とは異なる。空列では両方 0。

## 計算量

要素数 $N>0$、値幅 $U=\max A-\min A$。構築 $O(N)$、取得・照会 $O(\log N)$（$N=1$ では定数時間）。取得は上位ビット列の `select` を1回使う。値による境界探索は上位バケットを `select` で特定し、そのバケット内の下位ビットだけを二分探索する。`select` 自体も64ビットワードの累積個数を二分探索するので、値の取得は最悪定数時間ではない。空列や列全体の値域外の境界探索は定数時間。
非空列では、下位のビット幅を $\ell=\lfloor \log_2\max(1,\lfloor U/N\rfloor)\rfloor$ として、論理長は下位が $N\ell$ ビット、上位が $N+\lfloor U/2^\ell\rfloor+1$ ビット。ビット列とディレクトリの合計は $O(N\log(2+U/N))$ ビット（固定64ビット環境）。
