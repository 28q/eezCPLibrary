---
title: 辺ラベルを連結した整数の最小値を達成する経路
documentation_of: ../../daily/algorithm/SmallestJoinedRoadNumber.hpp
---

## 問題

無向道路を順に 1 から番号付けする。各駅への道路番号の十進連結が数として最小になる旅程について、値の剰余と桁数を求める。

## API

`SmallestJoinedRoadNumber::solve(n, roads, s, mod)`。駅は 0 始まり、両方向共通の道路番号は入力順の 1,2,…。`Value{digits,residue}`。始点は `{0,0}`、到達不能は `digits==-1`。`mod` は正の 32 bit 整数。

## 計算量

道路番号の桁数の総和を $D$ とすると、時間・空間 $O(N+D)$。

## なぜ正しいか

各道路を数字一桁ごとの有向鎖二本に展開する。先頭が 0 でないため数の順序はまず桁数、その次に辞書順となる。同じ数字列を持つ頂点集合ごとに BFS キューを分け、次の数字 0 から 9 の順に子集合を作れば、各点の初回確定が最小整数の経路になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SmallestJoinedRoadNumber.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,1},{1,2}};
    auto r=SmallestJoinedRoadNumber::solve(3,e,0,11);
    assert(r[2].digits==2 && r[2].residue==1);
}
~~~
{% endraw %}
