---
title: FM-indexによるバイト列の照合と出現位置
documentation_of: ../../daily/string/FMIndex.hpp
---

## 問題

固定バイト列 $S$ を前処理し、照会パターン $P$ が現れる位置の数と、各位置を求める。
前処理後は元の列や接尾辞配列の全体を持たない。

## API

- `eez::daily::FMIndex(s,period=32)`：文字列中の開始位置が $R=\mathrm{period}$ の倍数である接尾辞をサンプリングする。順位の倍数ではない。$R=0$ は `std::invalid_argument`。入力・パターンともに `std::string_view` で、NUL を含む全バイトを使える。
- `interval(p)`：一致する接尾辞の辞書順の半開区間。順位は0始まりで、順位0は空接尾辞。見つからない場合は空区間（挿入位置は保証しない）。
- `count(p)`：出現数。 `locate(row)`：順位 $[0,N]$ に対して開始位置を返す。順位0は位置 $N$ に対応し、範囲外は `std::out_of_range`。 `occurrences(p)`：出現開始位置を接尾辞の辞書順で返す。空パターンは全境界に一致するので `count("") == size()+1`。位置は数値順ではない。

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

長さ $N\ge2$ で構築時間 $O(N\log N)$。構築後の空間は $O(\lceil(N+1)/64\rceil+\lfloor N/R\rfloor)$ ワード（固定長のバイト頻度表を除く）。
長さ $M>0$ の `interval`・`count` は $O(M)$（各バイトで9段の rank）、空パターンは定数時間。
`locate` の LF 遷移は高々 $\min(R-1,N)$ 回。`occurrences` は一致数を $K$ として $O(M+K\min(R,N+1))$ 時間（$M=K=0$ では定数時間）。
