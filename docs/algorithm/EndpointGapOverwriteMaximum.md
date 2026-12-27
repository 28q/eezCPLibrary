---
title: 区間を両端の絶対差で上書きして最大総和を作る
documentation_of: ../../daily/algorithm/EndpointGapOverwriteMaximum.hpp
---

非負整数列で、長さ二以上の連続区間を選び、その全点を操作前の両端値の絶対差にする。到達可能な最大総和と具体的な操作を求める。

## API

`eez::daily::endpoint_gap_overwrite_maximum(a)`

最大総和と、実行順に並べた0始まり半開区間。 零回操作も可。返す構成は過程の操作数を最小化しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間（操作は定数本）。

## 使用例

~~~cpp
#include "daily/algorithm/EndpointGapOverwriteMaximum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=endpoint_gap_overwrite_maximum({1,7,1}); assert(p.score==18);
}
~~~

## 成立する理由

四点以上なら最大要素を残して離れた端の隣接対を二度操作し零にできる。最大要素とその零を結んで最大値の端を作り、反対端を同様に零にして全体へ複製する。三点では最初に触る区間別に残る値の上限が決まり、隣接対を二度上書きする構成でその上限も達せる。

**関連問題：** [CF1763C](https://codeforces.com/contest/1763/problem/C)
