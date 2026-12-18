---
title: FM-indexによるバイト列の照合と出現位置
documentation_of: ../../daily/string/FMIndex.hpp
---

## 問題

固定バイト列 $S$ を前処理し、照会パターン $P$ が現れる位置の数と、各位置を求める。
前処理後は元の列や接尾辞配列の全体を持たない。

## API

- `eez::daily::FMIndex(s,period=32)`：接尾辞位置を $R=\mathrm{period}>0$ ごとにサンプリングする。全バイトを使える。
- `interval(p)`：一致する接尾辞の辞書順の半開区間。順位 $0$ は空接尾辞。見つからない場合は空区間（挿入位置は保証しない）。
- `count(p)`：出現数。 `locate(row)`：指定順位の接尾辞の開始位置。 `occurrences(p)`：出現開始位置を接尾辞の辞書順で返す。空パターンは全境界に一致する。

~~~cpp
#include "daily/string/FMIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::FMIndex index("banana", 2);
    assert(index.count("ana") == 2);
    assert((index.occurrences("ana") == std::vector<std::size_t>{3, 1}));
}
~~~

## 計算量

長さ $N$ に対し構築 $O(N\log N+N)$。構築後の空間は $O(10\lceil(N+1)/64\rceil+N/R+1)$ ワード。
パターン長 $M$ に対し照会 $O(9M+1)$。1順位の位置復元は $O(9\min(R,N+1)+1)$。
