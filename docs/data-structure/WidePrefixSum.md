---
title: 符号なし整数列の点加算・区間和（高分岐木）
documentation_of: ../../fast/data-structure/WidePrefixSum.hpp
---

長さ $N$ の整数列と点加算・半開区間の照会列に対し、
各照会 $[l,r)$ の和 $\sum_{i=l}^{r-1}a_i$ を $2^w$ で割った余りを求めます。
$w=32,64$ のどちらかを選びます。総和が型の範囲内なら通常の整数和と一致します。

## API

`#include "fast/data-structure/WidePrefixSum.hpp"`。名前空間は `eez::fast` です。

| 呼び出し | 結果 |
| --- | --- |
| `WidePrefixSum<U> ds(n)` | 要素数 $n$ の零列を作る。 |
| `WidePrefixSum<U> ds(a)` | `vector<U>` の値から作る。 |
| `ds.add(i, d)` | $a_i$ に $d$ を加える。代入ではない。 |
| `ds.prefix_sum(r)` | $[0,r)$ の和を返す。 |
| `ds.sum(l, r)` | $[l,r)$ の和を返す。空区間は $0$。 |
| `ds.size()`, `ds.storage_bytes()` | 要素数、確保したブロックのバイト数を返す。後者はオブジェクトと静的なSIMDマスクを除く。 |

- `U` は `std::uint32_t` または `std::uint64_t`（省略時は64ビット）。
- 添字は 0 始まり。$0\le i<N$、$0\le l\le r\le N$ が呼び出し側の条件です。
  $N=0$ も有効です。長さは `int` で表せる非負整数とし、利用可能メモリにも従います。負の長さ、または `INT_MAX` を超える長さのベクタには `length_error`。添字の前提違反はリリースビルドで検査されません。
- 通常の C++20 で利用でき、AVX2 無効時はスカラー実装になります。
  `-mavx2` でビルドしたバイナリの実行には AVX2 が必要です。実行時の命令セット切替はしません。
  複数の翻訳単位からこのヘッダーを使うときは、すべて同じ AVX2 設定でコンパイルしてください。
- 任意のモノイド、区間最小値、境界探索を扱う汎用セグメント木ではありません。

```cpp
#include "fast/data-structure/WidePrefixSum.hpp"
#include <cassert>
#include <cstdint>
#include <vector>
int main() {
    eez::fast::WidePrefixSum<std::uint64_t> a(std::vector<std::uint64_t>{2, 7, 1});
    a.add(1, 4);
    assert(a.sum(1, 3) == 12);  // 11 + 1
    assert(a.prefix_sum(0) == 0);
}
```

## 計算量

1 ブロックは64バイトで、分岐数 $B=64/\mathrm{sizeof}(U)$ です。
各ノードは、その子に入る直前までの総和を $B$ 個持ちます。

| 操作 | 時間 | 内容 |
| --- | --- | --- |
| 構築 | $O(N)$ | 子ブロックの総和を上へ渡し、各ブロックを排他的累積和に変換。 |
| 点加算 | $O(\log_B N)$ | 各段で、更新した子より後のスロットにだけ加算。AVX2 なら1段につき32バイトのベクトル2本を処理。 |
| 累積和・区間和 | $O(\log_B N)$ | 各段のスロットを読んで加算。区間両端の共通の上位桁は差で消えるため読まない。 |
| 両端点が同一ブロックの区間和 | $O(1)$ | 末端の累積和スロット2個の差。右端が次のブロックの先頭なら、この条件には当てはまらない。 |

空間は $O(N)$。$r=N$ も同じ方法で読めるよう、末端に番兵スロットを用意しています。
$B$ は固定で、$N\le 1$ のコストは定数です。スカラーの更新は各段で最大 $B-1$ 個のワードを書き換えます。

## 実測と選び方

AMD EPYC 9V74、GCC 14.2、単一コア固定、双方とも `-O3 -DNDEBUG -march=native`。
比較対象は [AtCoder Library の fenwick_tree](https://github.com/atcoder/ac-library/blob/864245a00b00dd008d1abfdc239618fdb7d139da/atcoder/fenwicktree.hpp)。
各条件で同じ25万操作を処理し、構築・乱数生成を除いてウォームアップ後5回の中央値を取ります。
速度比は「ACLの時間÷本実装の時間」。すべてのチェックサムを照合しています。

| 型・要素数 | 操作列 | 本実装 ns/操作 | ACL ns/操作 | 速度比 |
| --- | --- | ---: | ---: | ---: |
| 32 bit・20万 | 一様、更新50% | 12.94 | 19.50 | 1.51 |
| 32 bit・100万 | 一様、更新90% | 10.19 | 35.72 | 3.51 |
| 32 bit・100万 | 一様、更新100% | 9.45 | 40.85 | 4.32 |
| 64 bit・100万 | 長さ16以下、照会のみ | 12.79 | 40.22 | 3.15 |
| 64 bit・100万 | 一様、照会のみ | 43.42 | 44.97 | 1.04 |
| 64 bit・100万 | 連続256点に集中、更新90% | 19.37 | 16.27 | 0.84 |

最後の条件では ACL の方が速く、照会のみで更新がない場合は静的な累積和表のほうがシンプルです。
100万要素のブロック領域は32ビットで 4,266,880 B、64ビットで 9,143,168 B
（ACLの要素領域は 4,000,000 B、8,000,000 B）。速度と引き換えに少し多くメモリを使います。
プロセッサ・キャッシュ・入力分布に依存する値で、倍率の保証はありません。

[比較手順とコード](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/wide_prefix_sum.cpp)・
[120条件の測定値](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/results/wide_prefix_sum_epyc.csv)。
実装はこのライブラリ用に新規に記述しました。高分岐の累積和木に関する背景：[Pibiri & Venturini, Practical Trade-Offs for the Prefix-Sum Problem](https://arxiv.org/abs/2006.14552)。

## 検証

[Point Add Range Sum](https://judge.yosupo.jp/problem/point_add_range_sum) の制約では64ビットで総和が収まります。
公式生成入力21件をローカルで処理し、入力・出力の公開 SHA-256 と、参照解の出力に一致しました。
32/64ビットの桁あふれ、空・端点、2冪付近・同一ブロックの区間は別の素朴な広幅累積和でも照合しています。
