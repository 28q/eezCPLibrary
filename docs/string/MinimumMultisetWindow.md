---
title: 必要な重複個数を満たす最短の窓
documentation_of: ../../daily/string/MinimumMultisetWindow.hpp
---

## 問題

必要な要素の多重集合に対して、逐次入力される列から、各要素を必要個数以上含む最短の連続区間を求める。並び順は条件に含めない。

## API

- `MinimumMultisetWindow(requirements,less={})`：必要な要素を出現個数だけ渡す。比較 `less` の両方向が偽なら同じ要素とみなす。
- `push(x)`：1要素を追加し、その位置で終わる最短の有効な半開区間を返す。なければ `nullopt`。
- `best()`：入力済みの全体で最短の区間。同じ長さなら左端が最小のものを返す。
- `processed()`：入力済みの要素数。`reset()`：必要な多重集合を保ったまま本文を空に戻す。
- 必要な多重集合が空なら、各末尾で空区間が最短。全体の最短区間は $[0,0)$。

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
構築 $O(R\log(\sigma+1))$、各追加 $O(\log(\sigma+1))$、領域 $O(R)$。全体の最短窓の照会は $O(1)$。リセットは $O(\sigma)$。

必要な個数だけ各値の直近の位置を保持する。すべての値の必要個数を満たすために、各値の保持位置の最小値を越えて区間の左端を進めることはできない。
