---
title: 全位置のハミング距離（出現対列挙＋畳み込み）
documentation_of: ../../fast/string/AlignmentHammingProfile.hpp
---

## 問題

長さ $N$ の列 $T$ と長さ $M$ の列 $P$ に対し、各開始位置 $s$ で $T[s,s+M)$ と $P$ が異なる位置数を求める。距離の上限を事前に与える必要はない。

## API

- `eez::fast::alignment_hamming_profile(text, pattern)` は `vector<int>` を返す。文字列（`std::string_view`）、同じ64ビット以下の整数型の2つの `std::span` または `std::vector` に対応する（`vector<bool>` は除く）。文字列はバイト単位で、文字コードの変換は行わない。
- 第3引数に `AlignmentHammingStats*` を渡すと、直接比較か（`direct`）、単一記号窓か（`homogeneous`）、疎・密経路で処理した共有記号種類数（`sparse_symbols,dense_symbols`）を返す。
- 長さは $N\le 2^{23}$。超過時は `std::length_error`。$M>N$ なら空、$M=0$ なら長さ $N+1$ の零列。

同じ文字列の**特定の2区間**について、小さな上限までの距離や不一致位置だけを調べる場合は [HammingIndex](https://28q.github.io/eezCPLibrary/daily/string/HammingMatching.hpp.html) を使う。

## 仕組み

距離は「パターン長 − 一致数」。共有記号 $c$ ごとに、テキスト側の出現位置 $i$ とパターン側の出現位置 $j$ で、$0\le i-j\le N-M$ となる対を数える。

- **疎**：有効な $i$ の範囲を尺取りで求め、各対で $s=i-j$ の一致数を増やす。
- **密**：出現位置の0/1列と逆順にしたパターン側の0/1列をNTTで畳み込む。シフト $s$ は係数 $s+M-1$。長さ $Q\ge N$ の巡回畳み込みで、それより $Q$ 大きい添字は線形畳み込みの最大添字 $N+M-2$ を超えるため、この部分に折り返しは混ざらない。密な記号の周波数領域の積を加算してから一度だけ逆変換する。各シフトの一致数は $M<998244353$ なので法による誤差はない。

疎・密は有効な対の個数を基に選ぶ。出力シフトまたはパターンが短ければ直接比較、パターンが単一記号なら窓の不一致数を線形更新できる。

## 計算量

$1\le M\le N, N\ge2$ とし、$Q$ を $N$ 以上の最小の2冪、$E_c$ を記号 $c$ の有効な出現対数とする。
記号集約の後の時間は $O(N+M+\sum_c\min(E_c,Q\log Q))$、領域は $O(N+M+Q)$。
記号集約は記号値の幅が $O(N+M)$ なら線形、それ以外はソートで $O((N+M)\log(N+M))$。
出現数 $t_c,p_c$ に対し $E_c\le t_cp_c$ なので、和の項は Cauchy–Schwarz より $O(\sqrt{N M Q\log Q})$。共有記号が少ない場合は記号数を掛けた $O(Q\log Q)$ も上界になる。

GCCでAVX2・BMI・BMI2・LZCNT・POPCNTすべてを有効にしたビルドでは高速NTTを使い、それ以外はポータブルNTTを使う。実行時のCPU判定は行わない。

## 速度の目安

`benchmarks/alignment_hamming_profile.cpp` で素朴な全シフト比較と全出力を照合した。GCC 14 `-O3`、固定シード、5回の中央値。倍率は入力・CPU依存。

| テキスト長 / パターン長・入力 | ポータブル | 高速NTTを有効化 |
| --- | ---: | ---: |
| 32768 / 12000、4記号 | 1.43倍 | 13.19倍 |
| 24000 / 9500、広い値域の整数 | 8.55倍 | 6.02倍 |
| 20480 / 7200、一頻出記号＋多種の低頻度記号 | 6.25倍 | 20.29倍 |
| 64 / 17、4記号 | 0.85倍 | 0.94倍 |

**入力が 0/1 のみなら**、特に短いパターンでは [PackedBinaryHamming](https://28q.github.io/eezCPLibrary/daily/string/PackedBinaryHamming.hpp.html) のワード単位の比較も候補になる。全シフトの距離を求め、ビット列の構築も含めた比較では、$N=32768,M=1024$ のポータブル版は packed 比 0.21–0.26 倍、AVX2 版は 1.47–1.61 倍だった。$M=12000$ ではそれぞれ 2.14–3.30 倍、8.59–8.85 倍。値の範囲は等確率・偏りありの2入力で、どちらも POPCNT を有効にした5回の中央値。再現用：`benchmarks/alignment_hamming_binary.cpp`。

## 使用例

~~~cpp
#include "fast/string/AlignmentHammingProfile.hpp"
#include <cassert>
int main() {
    auto d=eez::fast::alignment_hamming_profile("abacaba","aba");
    assert(d==std::vector<int>({0,3,1,3,0}));
    const std::vector<long long> t{-9,30,-9,28}, p{-9,28};
    assert(eez::fast::alignment_hamming_profile(t,p)==std::vector<int>({1,2,0}));
}
~~~
