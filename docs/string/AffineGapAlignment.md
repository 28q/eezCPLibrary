---
title: アフィンギャップ費用での大域アラインメント
documentation_of: ../../daily/string/AffineGapAlignment.hpp
---

## 問題

2つの文字列を、両方の文字を対応させるか、片方だけの文字を置く列で先頭から末尾まで整列する。
不一致と連続するギャップに費用を課し、最小費用と整列の一例を求める。

## API

名前空間は `eez::daily`。

- `affine_gap_alignment(a,b,{mismatch,open,extend},traceback=true)`：一致は費用 $0$、長さ $L\geq 1$ の同じ側のギャップは $\mathrm{open}+(L-1)\mathrm{extend}$。両入力は `std::string_view`（バイト単位）。`pair` の不一致は `mismatch`。ギャップの側が変わると新しく開く。不一致を置く代わりに、反対側のギャップを直に続けることもできる。
- 結果の `cost` は最小費用。 `columns` の `pair`・`first_only`・`second_only` は、それぞれ消費する入力を表す。 列は先頭からの順序で、`pair` は両方、`first_only` は a のみ、`second_only` は b のみから各1バイトを消費する。`traceback=false` なら `columns` は空で、最小費用は同じ。
- 費用は `uint64_t`。$$(\lvert a\rvert+\lvert b\rvert)\max(\mathrm{mismatch},\mathrm{open},\mathrm{extend})<2^{64}-1$$ を満たさない長さ・費用の組は `std::length_error`。片方だけが空なら、空でない側すべてが連続した1つのギャップになる。

~~~cpp
#include "daily/string/AffineGapAlignment.hpp"
#include <cassert>
int main() {
    const auto out = eez::daily::affine_gap_alignment("ABCD", "AD", {10, 3, 1});
    assert(out.cost == 4 && out.columns.size() == 4);
}
~~~

## 計算量

両方が非空なら、長さ $N,M$ に対して時間 $O(NM)$。
片方だけが空なら長い側に対して線形、両方空なら定数時間。追加空間は復元ありで DP 状態数に比例し、復元なしでは第2入力に対し $O(M)$。
