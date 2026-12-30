---
title: 重複個数を指定した多重集合を含む最短連続区間（窓）
documentation_of: ../../daily/string/MinimumMultisetWindow.hpp
---

## 問題

必要な要素の多重集合に対して、逐次入力される列から、各要素を必要個数以上含む最短の連続区間を求める。並び順は条件に含めない。

## API

- `MinimumMultisetWindow(requirements,less={})`：必要な要素を出現個数だけ渡す。比較 `less` は厳密弱順序とし、両方向が偽なら同じ要素とみなす。入力列の参照は保持しない。
- `push(x)`：1要素を追加し、現在の入力長を右端とする、0始まりの最短有効半開区間を返す。追加した要素が要求外でも、有効ならその右端の区間を返す。なければ `nullopt`。
- `best()`：入力済みの全体で最短の区間。同じ長さなら左端が最小のものを返す。
- `processed()`：入力済みの要素数。`reset()`：必要な多重集合を保ったまま本文を空に戻す。
- 必要な多重集合が空なら、$i$ 回の追加後の `push` は空区間 $[i,i)$ を返す。全体の最短区間は $[0,0)$。

~~~cpp
#include "daily/string/MinimumMultisetWindow.hpp"
#include <cassert>
#include <string_view>
int main() {
    eez::daily::MinimumMultisetWindow window(std::string_view("aab"));
    for (char c : std::string_view("xbaa")) window.push(c);
    const auto r=window.best();
    assert(r && r->first==1 && r->second==4);
}
~~~

## 計算量

必要要素の合計を $R$、その異なる種類数を $\sigma$ とする。
$\sigma\ge2$ で構築 $O(R\log\sigma)$、各追加 $O(\log\sigma)$。1種類なら構築 $O(R)$・各追加は定数時間で、要件が空なら構築も定数時間。領域 $O(R)$。全体の最短窓の照会は $O(1)$、リセットは種類数に線形（空なら定数時間）。

必要な個数だけ各値の直近の位置を保持する。すべての値の必要個数を満たすために、各値の保持位置の最小値を越えて区間の左端を進めることはできない。
