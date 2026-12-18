---
title: 円周上での最小間隔の最大化
documentation_of: ../../daily/geometry/CircularMaximinSpacing.hpp
---

## 問題

周長 $C$ の円周上に候補点が並んでいる。異なる入力番号から $K$ 個を選び、円周順で隣り合う選択点間の最小弧長を最大化する。座標が増える向きの弧長を使い、最後から最初への折り返しも含む。弦長ではない。

## API

- `CircularMaximinSpacing(circumference, positions)`：周長は正、候補座標は $[0,C)$。周長と座標は符号なし64ビット。周長0は `std::invalid_argument`、候補座標が $[0,C)$ の外なら `std::out_of_range`。同座標の候補も別の入力番号として扱う。
- `solve(k)`：最大の最小間隔 `gap` と、円周順（座標0をまたぎ得る）の元の0始まり入力番号 `indices`。 $K>N$ なら `nullopt`。 $K=1$ の間隔は $C$、 $K=0$ は `std::invalid_argument`。同じ最適値なら一例だけ返す。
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

候補数 $N\ge2$ で構築時間 $O(N\log N)$、領域 $O(N)$。$2\le K\le N$ の照会で $B$ を $\lfloor C/K\rfloor$ のビット数とすると、時間 $O((B+1)N)$、追加領域 $O(N)$。$B=0$ でも復元で走査する。$K=1$ または $K>N$ は定数時間。

最小間隔を固定すると、始点ごとに最も早く次の点を選ぶ貪欲法が最終点を最も手前にする。全始点から $K-1$ 回後の点を、次の点への辺を逆向きにたどる木の深さ優先探索で調べる。
