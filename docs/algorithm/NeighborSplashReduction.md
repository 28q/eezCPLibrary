---
title: 中心と両隣に範囲ダメージを与えて指定値まで下げる
documentation_of: ../../daily/algorithm/NeighborSplashReduction.hpp
---

許可された中心に一手を使い、中心を A、両隣を B だけ減らす。ただし各点はそれぞれの指定目標値で止まる。 最小手数と、各中心を選ぶ回数。

## API

`eez::daily::neighbor_splash_reduction(p,q,allowed,a,b,cell_budget)`

A,B は正、allowed は 0/1。飽和処理のため最適回数は任意順に実行可。不正・不能は `std::nullopt`、既定 800 万表セル・整数上限超過は `std::length_error`。

**計算量：** $O(N(K+1)^2)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/NeighborSplashReduction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,5,2},q(3),allowed{0,1,0};
    auto a=neighbor_splash_reduction(p,q,allowed,3,1);
    assert(a && a->moves==2 && a->uses[1]==2);
}
~~~

## 成立する理由

必要減少量を $D_i=P_i-Q_i$ と置くと、中心の実行回数 x は $Bx_{i-1}+Ax_i+Bx_{i+1}\ge D_i$ を満たせばよい。各一手が担当する全位置に最低でも $\min(A,B)$ 効くので、各中心の回数を $K=\lceil\max D_i/\min(A,B)\rceil$ より大きくする必要はない。隣り合う回数 $(u,v)$ を状態とし、次の回数 z を決めると u への下限が決まる。v ごとに u の接尾最小値を取って遷移し、前駆から回数を復元する。
