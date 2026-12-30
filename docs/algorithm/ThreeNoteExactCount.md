---
title: 三種類の整数係数の非負整数解（変数の総和も指定）
documentation_of: ../../daily/algorithm/ThreeNoteExactCount.hpp
---

互いに異なる三つの正の額面がある。使う紙幣の合計枚数と支払う総額の両方が指定される。 すべての非負枚数解の個数と、可能なら一つの内訳を求める。

## API

`three_note_count(denominations,notes,amount)`。入力順の内訳を `example`、組数を `count` に返す。額面と枚数は $10^9$ 以下、金額は非負64ビット。汎用の長方形内整数解APIを使い、第三の非負制約を別途処理する。

~~~cpp
#include "daily/algorithm/ThreeNoteExactCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=three_note_count({10000,5000,1000},9,45000); assert(p.count==2 && p.example);
}
~~~

## 正当性と計算量

小・中・大の額面を $a<b<c$、中・大の枚数を $x,y$ とおくと $(b-a)x+(c-a)y=amount-aN$。既存の LinearDiophantineBox で $0\le x,y\le N$ の解を $x$ 昇順に並べる。次解へ移ると $x+y$ は $(c-b)/\gcd(b-a,c-a)>0$ 増える。したがって三枚目も非負という条件 $x+y\le N$ を満たす解は接頭辞で、末端を二分探索すればよい。

最大額面 $V$、総枚数 $N$ として時間 $O(\log(V+2)+\log(N+2))$、空間 $O(1)$。
