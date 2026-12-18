---
title: 関数グラフ上の二者の初回合流 (FunctionalRendezvous)
documentation_of: ../../daily/graph/FunctionalRendezvous.hpp
---

各頂点の移動先が一つに決まる関数グラフと、二者の初期頂点・一ラウンド当たりの移動歩数が与えられる。二者が同じ頂点にいる最初のラウンドを求める。

## 問題例

同じ遷移規則で毎回異なる歩数を進む二者が、初めて同じ場所に着く時刻を求める。

閉路に入る前は残り深さを比較し、両方が閉路に入った後は位置の合同式を解く。

## API

`FunctionalRendezvous(successor)`: 各頂点から一歩進んだ先の頂点を格納した列を受け取ります。
`first_meeting(u,v,a=1,b=1)`: 頂点 `u,v` から一ラウンドごとにそれぞれ `a,b` 歩進めます。
最初の合流があれば `RendezvousMeeting{round, vertex}`、なければ `nullopt`。
歩数は正の `uint64_t`。同じ頂点から出発するときはラウンド $0$ を返します。
同じラウンドの途中で一時的に行き会うだけでは合流と判定しません。

## 計算量

構築・領域 $O(N)$、クエリ $O(\log^2(N+2))$（同速で同じ深さの尾の二分探索）、その他 $O(\log(N+2))$。
頂点数を $N$、辺数を $M$ とします。C++20、AVX2 不要です。

```cpp
#include "daily/graph/FunctionalRendezvous.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<int> successor{1, 2, 0};
    const auto hit = FunctionalRendezvous(successor).first_meeting(0, 1, 2, 1);
    assert(hit && hit->round == 1 && hit->vertex == 2);
}
```
