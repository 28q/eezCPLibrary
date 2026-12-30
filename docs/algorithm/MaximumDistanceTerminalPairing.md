---
title: 木の端点集合のペア分割で木距離和を最大化
documentation_of: ../../daily/algorithm/MaximumDistanceTerminalPairing.hpp
---

## 問題

木上の相異なる偶数個の指定駅を二駅ずつ組み、各対の距離の総和を最大にする組と値を求める。

## API

`MaximumDistanceTerminalPairing::solve(parent, marked, length)`。`length[v]` は親辺の非負 32 bit 長で根の値は無視。重複なし・偶数個の 0 始まり駅を指定する。`total` が 64 bit に収まらなければ `overflow_error`。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

指定駅が全体で $2k$ 個、ある辺の片側に $s$ 個あれば、その辺を通せる組は高々 $\min(s,2k-s)$ 個。DFS 順で指定駅を円周に並べ、正反対の $k$ 番離れた駅同士を組む。部分木は連続区間なのでどの辺でも小さい側の全駅が反対側と組み、全ての上界を同時に満たす。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MaximumDistanceTerminalPairing.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<int> p{-1,0,0,0}, mark{0,1,2,3};
    const std::vector<std::uint32_t> w{0,1,2,3};
    auto z=MaximumDistanceTerminalPairing::solve(p,mark,w);
    assert(z.total==6 && z.pairs.size()==2);
}
~~~
{% endraw %}
