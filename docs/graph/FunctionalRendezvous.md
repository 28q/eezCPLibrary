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
歩数は正の `uint64_t`。$0$ は例外で、同じ頂点から出発する場合でも例外です。
有効な歩数で同じ頂点から出発すると、ラウンド $0$ を返します。
同じラウンドの途中で一時的に行き会うだけでは合流と判定しません。
一ラウンドごとの歩数は異なってよく、各ラウンド終了時の頂点のみを比較します。

## 計算量

構築・領域 $O(N)$、クエリ $O(\log^2(N+2))$（同速で同じ深さの尾の二分探索）、その他 $O(\log(N+2))$。
頂点数を $N$ とし、1 ラウンド中の移動を一歩ずつシミュレートしません。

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
