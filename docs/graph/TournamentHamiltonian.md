---
title: トーナメントのハミルトン路・閉路
documentation_of: ../../daily/graph/TournamentHamiltonian.hpp
---

異なる各二頂点間にちょうど一方向の辺を持つトーナメントに対し、全頂点を一度ずつ通る有向路や閉路を求める。

辺の向きは `beats(a,b)` が真のとき $a$ から $b$。比較関数のトーナメント条件は入力側で保証する。頂点数 2 以下に閉路はない。

## 問題例

総当たり戦の勝敗表に対し、隣同士で前の選手が後ろの選手に勝つ並びと、最後の選手も最初に勝つ環状順序を求める。

## API

- `tournament_hamiltonian_path(n, beats)`: 常に存在する有向路を頂点列で返す。
- `tournament_hamiltonian_cycle(n, beats)`: 存在時には最後から最初にも辺がある頂点列を、存在しない場合は `nullopt` を返す。

## 計算量

経路の時間は配列挿入込みで $O(N^2)$、辺の向きの照会は $O(N\log(N+2))$。閉路の時間は最悪 $O(N^3)$、領域はともに $O(N)$。小さな閉路に外側の頂点を一個または二個ずつ挿入する。

```cpp
#include "daily/graph/TournamentHamiltonian.hpp"
int main() {
    auto beats=[](int a,int b){return (a+1)%3==b;};
    auto c=eez::daily::tournament_hamiltonian_cycle(3,beats);
    return !(c && c->size()==3 && beats(c->back(),c->front()));
}
```
