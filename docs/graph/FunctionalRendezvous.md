---
title: 関数グラフの固定歩幅による最小同時到達時刻
documentation_of: ../../daily/graph/FunctionalRendezvous.hpp
---

関数グラフの遷移 $f$、頂点 $u,v$、正整数 $a,b$ に対し、$f^{at}(u)=f^{bt}(v)$ を満たす最小の非負整数 $t$ とその頂点を求める。

## 問題例

例えば $a=1,b=2$ の場合、同じ整数時刻 $t$ に $u$ から $t$ 歩、$v$ から $2t$ 歩進んだ頂点を比較する。

閉路に入る前は残り深さを比較し、両方が閉路に入った後は位置の合同式を解く。

## API

`FunctionalRendezvous(successor)`: 各頂点から一歩進んだ先の頂点を格納した列を受け取る。後続頂点は $0$ 以上 $N$ 未満。空列の構築も可能だが、有効な照会はない。
`first_meeting(u,v,a=1,b=1)`: 頂点 `u,v` から1時刻ごとにそれぞれ `a,b` 歩進めます。
最初の合流があれば `RendezvousMeeting{round, vertex}`、なければ `nullopt`。
歩数は正の `uint64_t`。$0$ は `std::invalid_argument` で、同じ頂点から出発する場合でも例外。範囲外の初期頂点・後続頂点は `std::out_of_range`。照会では頂点より先に歩数を検査する。
有効な歩数で同じ頂点から出発すると、時刻 $0$ を返します。
整数時刻の途中の通過頂点の一致は数えない。
歩数は二者間で異なってよいが、時刻によらず一定。各整数時刻の頂点のみ比較する。成功時の最小時刻は高々 $N-1$。

## 計算量

構築・領域 $O(N)$、クエリ $O(\log^2 N)$（同速で同じ深さの尾の二分探索）、その他 $O(\log N)$。頂点が $1$ 個なら有効な照会は定数時間。
頂点数を $N$ とし、各歩を逐次シミュレートしない。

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
