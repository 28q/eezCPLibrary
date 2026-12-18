---
title: アフィンギャップ費用での大域アラインメント
documentation_of: ../../daily/string/AffineGapAlignment.hpp
---

## 問題

2つの文字列を、両方の文字を対応させるか、片方だけの文字を置く列で先頭から末尾まで整列する。
不一致と連続するギャップに費用を課し、最小費用と整列の一例を求める。

## API

名前空間は `eez::daily`。

- `affine_gap_alignment(a,b,{mismatch,open,extend},traceback=true)`：一致は費用 $0$、長さ $L\geq 1$ の同じ側のギャップは $\mathrm{open}+(L-1)\mathrm{extend}$。ギャップの側が変わると新しく開く。
- 結果の `cost` は最小費用。 `columns` の `pair`・`first_only`・`second_only` は、それぞれ消費する入力を表す。 `traceback=false` なら `columns` は空。
- 費用は `uint64_t`。$(|a|+|b|)\max(\mathrm{mismatch},\mathrm{open},\mathrm{extend})<2^{64}-1$ が必要。

~~~cpp
#include "daily/string/AffineGapAlignment.hpp"
#include <cassert>
int main() {
    const auto out = eez::daily::affine_gap_alignment("ABCD", "AD", {10, 3, 1});
    assert(out.cost == 4 && out.columns.size() == 4);
}
~~~

## 計算量

長さを $N,M$ として、時間 $O((N+1)(M+1))$。
追加空間は復元ありで $O((N+1)(M+1))$、復元なしで $O(M+1)$。
