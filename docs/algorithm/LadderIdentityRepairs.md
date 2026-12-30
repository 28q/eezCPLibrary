---
title: 隣接交換を高々3個追加して順列を恒等にする構成
documentation_of: ../../daily/algorithm/LadderIdentityRepairs.hpp
---

複数の縦線と段ごとの横棒の配置に対し、横棒を高々3本追加し、すべての縦線が最上段から同じ番号の最下段へ着くようにする。可能なら最少の追加と位置を求める。

## API

`ladder_identity_repairs(g,limit=3)`。幅 $W$ の0/1盤は $W+1$ 本の縦線の間を表す。同段で隣接する横棒は不可。limitは0〜3。入力が元々恒等なら空の列。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LadderIdentityRepairs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=ladder_identity_repairs({"10","00"});
    assert(a&&a->size()==1&&(a->front()==Cell{1,0}));
}
~~~
{% endraw %}

## 正当性

追加本数を小さい順に固定し、位置番号が増える順の組のみ調べる。重なり・横隣接は除外できる。完成したあみだを実際に通り抜け、全始点の終点が一致するか判定するため、最初に見つけたものが最少。

## 計算量・制約

横棒候補 $N=HW$、上限 $K\leq3$。非空盤で最悪時間 $O(N^{K+1})$、領域 $O(N+W)$。
