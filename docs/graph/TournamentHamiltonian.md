---
title: トーナメントのハミルトン路・閉路
documentation_of: ../../daily/graph/TournamentHamiltonian.hpp
---

異なる各二頂点間にちょうど一方向の辺を持つトーナメントに対し、全頂点を一度ずつ通る有向路や閉路を求める。

行列の保持や辺の反転、次数、強連結成分、到達判定も必要なら [Tournament](https://28q.github.io/eezCPLibrary/daily/graph/Tournament.hpp.html) を利用できる。このヘッダの自由関数は行列を保持せずに使用できる。

辺の向きは `beats(a,b)` が真のとき $a$ から $b$。異なる二頂点に対し `beats(a,b)` と `beats(b,a)` の一方だけが真であること。
推移律は不要です。トーナメントであることは入力側で保証し、コールごとに向きを変えないこと。比較ソートの比較器と異なり、推移律に基づく順序は仮定しない。`beats(v,v)` は呼ばない。

## 問題例

トーナメント（任意の異なる二頂点間に一方の向きの辺がある有向グラフ）のハミルトン路・閉路を求める。

## API

- `tournament_hamiltonian_path(n, beats)`: 頂点番号 $0$ から $N-1$ の全頂点を含む有向路を返します。$N=0$ では空列。
- `tournament_hamiltonian_cycle(n, beats)`: 存在時には最後から最初にも辺がある頂点列を返します。先頭を末尾に繰り返しません。$N\le2$ を含め、閉路がなければ `nullopt`。$N\ge3$ の場合、閉路が存在することとトーナメントの強連結性は同値。負の頂点数は両関数とも `std::invalid_argument`。

## 計算量

経路の時間は配列挿入込みで $O(N^2)$、辺の向きの照会は $O(N\log N)$。閉路の時間は最悪 $O(N^3)$、領域はともに $O(N)$。有向路では、挿入先の左隣が新頂点に勝ち、右隣は新頂点に負ける境界を二分探索する。既存経路全体で勝敗が単調である必要はない。閉路では、小さな閉路に外側の頂点を一個または二個ずつ挿入します。頂点数が $1$ 以下なら辺の向きを照会する必要はない。

```cpp
#include "daily/graph/TournamentHamiltonian.hpp"
int main() {
    auto beats=[](int a,int b){return (a+1)%3==b;};
    auto c=eez::daily::tournament_hamiltonian_cycle(3,beats);
    return !(c && c->size()==3 && beats(c->back(),c->front()));
}
```
