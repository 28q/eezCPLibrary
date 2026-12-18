---
title: 末尾追加できる長さ別の異なる部分列の数
documentation_of: ../../daily/string/CappedDistinctSubsequenceLengths.hpp
---

## 問題

列の末尾に要素を追加しながら、指定された長さの異なる部分列の個数を求める。
異なる添字から作っても値列が同じなら1つと数える。個数は指定した上限で打ち切る。

## API

- `eez::daily::CappedDistinctSubsequenceLengths<Token>(max_length,cap,compare)`：長さ $0$ から `max_length` を管理する。上限 `cap` は既定で `UINT64_MAX`。
- `append(token)`：末尾に要素を追加する。比較器で同値な値は同じ文字とみなす。
- `count(length)`：真の個数と `cap` の小さい方。長さが最大管理長を超えると `out_of_range`。等号と超過は区別しない。空部分列は1種類で、上限0なら0になる。
- `size()`、`max_length()`、`cap()` は現在の列長、最大管理長、個数上限。

~~~cpp
#include "daily/string/CappedDistinctSubsequenceLengths.hpp"
#include <cassert>
#include <string_view>
int main() {
    eez::daily::CappedDistinctSubsequenceLengths<char> index(4, 3);
    for (char c : std::string_view("abab")) index.append(c);
    assert(index.count(0) == 1 && index.count(1) == 2 && index.count(2) == 3);
}
~~~

## 計算量

長さ別の個数を末尾の値で分ける。値 $x$ の追加で、$x$ で終わる候補は、それ以前の長さが1短い全候補に $x$ を付けた集合に置き換わる。
各末尾の候補数は上限で打ち切るが、その和は広い整数で保持するので、置き換え時の減算で情報を失わない。

最大管理長 $K$、現れた値の種類数 $D$ に対して、追加1回は時間 $O(K+\log(D+1)+1)$。
照会は $O(1)$、保存領域は $O((K+1)(D+1))$。

## 検証問題

- [Codeforces 1183E: Subsequences (easy version)](https://codeforces.com/problemset/problem/1183/E)（長い部分列から必要数を選ぶ）
