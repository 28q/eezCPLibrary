---
title: 木の頂点別の重み付き距離モーメント
documentation_of: ../../daily/tree/TreeDistanceMoments.hpp
---

頂点に質量、辺に長さを持つ森に対し、各頂点から同じ成分の頂点への距離の冪を、相手の質量で重み付けして合計する。

同じ連結成分だけを数える。辺の長さは非負。0 次の距離冪は距離が 0 でも 1。型は加減乗算ができ、長さと 0・1 を表せる環とする。整数型では中間値が型に収まること。

## 問題例

各地区に人口があり、木状道路に長さがある。各候補地から、人口で重み付けした距離の合計と距離の二乗和を求める。

## API

`tree_distance_moments<Ring>(mass, edges, degree)` に `MomentTreeEdge{u,v,length}` の列を渡す。結果の `result[v][k]` は頂点 $v$ の $k$ 次モーメント。

## 計算量

最高次数 $D$ として時間 $O(N(D+1)^2)$、領域 $O(N(D+1)+(D+1)^2)$。距離を辺の長さだけずらす変換を二項展開し、子側と親側の寄与を全根 DP で合成する。

```cpp
#include "daily/tree/TreeDistanceMoments.hpp"
int main() {
    std::vector<long long> m={1,2};
    std::vector<eez::daily::MomentTreeEdge> e={ {0,1,3} };
    auto a=eez::daily::tree_distance_moments<long long>(m,e,2);
    return !(a[0][0]==3 && a[0][1]==6 && a[0][2]==18);
}
```
