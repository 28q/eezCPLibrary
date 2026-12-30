---
title: 速度制約のある巡回多始点BFSによる最終領域割当
documentation_of: ../../daily/algorithm/TerritoryExpansionTurns.hpp
---

壁・空きマスと各陣営の初期領土を与える。陣営0,1,…が順に、自陣から自陣と空きが使える経路で速度分以内に届く全空きセルを占有する。これを繰り返した最終領土を求める。

## API

`territory_expansion_turns(a,speed)`。−2が壁、−1が空き、非負は陣営番号。全陣営の速度は正。境界は閉じている。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TerritoryExpansionTurns.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=territory_expansion_turns({{0,-1,-1,-1,1}},{1,2});
    assert((a.counts==std::vector<int>{2,3}));
}
~~~
{% endraw %}

## 正当性

各陣営に独立したBFSの前線を持ち、手番では速度回だけ層を進める。陣営順に所有権を確定するので、他陣営が既に取ったセルは通れない。新規占領が一手もない一巡で今後も変化しない。

## 計算量・制約

セル数 $N=HW$、陣営数 $P$、実行ラウンド数 $R$ として時間 $O(N+PR)$、領域 $O(N+P)$。
