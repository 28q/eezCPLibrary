---
title: ランレングス圧縮列の個数・出現位置
documentation_of: ../../daily/string/RunLengthIndex.hpp
---

## 問題

ランレングス圧縮された列に対して、展開せずに、指定区間にある値の個数と、第 $K$ 出現位置を求める。

## API

- `RunLengthIndex<T,Less>(runs,less={})`：`TextRun<T>{symbol,length}` の列。長さ0は無視し、隣り合う同値のランは統合する。`Less` は狭義弱順序。比較の両方向が偽なら同値とし、隣接ランを統合した後はそのランの最初の値を代表にする。
- `rank(x,r)` / `count(x,l,r)`：$[0,r)$ または $[l,r)$ 内の値 $x$ の個数。
- `select(x,k)` / `select_in(x,l,r,k)`：全体または $[l,r)$ 内の、値 $x$ の0始まり第 $k$ 出現の位置。存在しなければ `nullopt`。
- `size()` / `runs()`：展開長と統合後のラン数。`at(i)` / `run_at(i)`：位置 $i$ の値、または `Block{symbol,begin,end}`。いずれも内部データへの const 参照。
- 展開長が符号なし64ビットを超える場合は `std::overflow_error`。不正な位置・区間は `std::out_of_range`。空区間は有効で、個数は $0$、第 $k$ 出現は常に存在しない。列の変更や切り貼りは扱わない。

~~~cpp
#include "daily/string/RunLengthIndex.hpp"
#include <cassert>
int main() {
    const eez::daily::TextRun<char> runs[] = { {'a',4}, {'b',7}, {'a',6} };
    const eez::daily::RunLengthIndex<char> index(runs);
    assert(index.rank('a',10)==4 && index.select('a',4)==11);
    assert(index.count('a',2,15)==6 && index.select_in('a',2,15,2)==11);
}
~~~

## 計算量

入力ラン数 $R$、異なる値の種類数 $\sigma$ に対して、構築時間 $O(R\log(\sigma+2))$、領域 $O(R)$。
各照会は $R\ge2$ で $O(\log R)$、$R\le1$ では定数時間。値別のラン位置と累積個数を二分探索するため、展開長には依存しない。
