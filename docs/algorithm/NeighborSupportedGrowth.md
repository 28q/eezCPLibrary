---
title: 隣接する値が自身以上の位置だけに1を加算する列変換
documentation_of: ../../daily/algorithm/NeighborSupportedGrowth.hpp
---

現在値以上の高さの隣がある位置だけを 1 増やし、指定した高さ列へ成長させる。 到達可能なら強制される最小手数。

## API

`eez::daily::neighbor_supported_growth(p,q)`

左右どちらの直近の隣でもよい。長さ違い・減少の要求・支持不足は `std::nullopt`。孤立した一点は変化できない。 N が INT_MAX を超えると `std::length_error`。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NeighborSupportedGrowth.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,0}, q{2,3,2};
    assert(neighbor_supported_growth(p,q)==7);
    assert(!neighbor_supported_growth(p,std::vector<int>{0,3,0}));
}
~~~

## 成立する理由

増やす位置 $i$ には、最後の一手の直前に $Q_i-1$ 以上の隣が必要。高さは減らないので、目標列の隣にその高さがないなら不可能。逆にすべての増加を「到着する高さ」の小さい順に実行する。高さ $h$ を作るとき、指定した隣は、もとから高いか、または既に $h-1$ 以上まで成長しており支持できる。手数は各不足量の和。
