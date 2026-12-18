---
title: 円周上での最小間隔の最大化
documentation_of: ../../daily/geometry/CircularMaximinSpacing.hpp
---

## 問題

周長 $C$ の円周上に候補点が並んでいる。異なる入力番号から $K$ 個を選び、円周順で隣り合う選択点間の最小距離を最大化する。最後の点から最初の点までの間隔も数える。

## API

- `CircularMaximinSpacing(circumference, positions)`：周長は正、候補座標は $[0,C)$。周長と座標は符号なし64ビット。同座標の候補も別の入力番号として扱う。
- `solve(k)`：最大の最小間隔 `gap` と、円周順の入力番号 `indices`。 $K>N$ なら `nullopt`。 $K=1$ の間隔は $C$、 $K=0$ は例外。
- 同じ入力番号を2度選ばない。同座標の複数候補を選ぶと最小間隔は0。

~~~cpp
#include "daily/geometry/CircularMaximinSpacing.hpp"
#include <cassert>
int main() {
    const std::uint64_t p[] = {0,2,4,9};
    const eez::daily::CircularMaximinSpacing index(12,p);
    const auto r=index.solve(3);
    assert(r && r->gap==3 && r->indices.size()==3);
}
~~~

## 計算量

候補数 $N$、$C/K$ のビット数 $B$ に対し、構築時間 $O(N\log N)$、照会時間 $O((B+1)N)$、領域 $O(N)$。

最小間隔を固定すると、始点ごとに最も早く次の点を選ぶ貪欲法が最終点を最も手前にする。全始点から $K-1$ 回後の点を、次の点への辺を逆向きにたどる木の深さ優先探索で調べる。
