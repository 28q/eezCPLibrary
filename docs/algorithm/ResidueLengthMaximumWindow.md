---
title: 長さの剰余を指定した連続区間の最大和を求める
documentation_of: ../../daily/algorithm/ResidueLengthMaximumWindow.hpp
---

整数列に対し、長さを $M$ で割った余りが指定値になる非空連続区間のうち、要素和が最大となるものを求める。

## API

`eez::daily::residue_length_maximum_window(a,mod,residue=0)`

最大 sum と半開区間 [l,r)。可能な長さがなければ nullopt。 $M\ge1,\;0\le residue<M$。要素が全て負でも非空を保つ。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(\min(N+1,M))$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ResidueLengthMaximumWindow.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=residue_length_maximum_window({-1,-2,-3},2); assert(q && q->sum==-3 && q->l==0 && q->r==2);
}
~~~

## 成立する理由

右端の剰余から左端の剰余が決まる。その剰余の過去の最小接頭和を引けば最大。問い合わせの後で現在の接頭和を登録するので空区間は候補に入らない。

**関連問題：** [LC3381](https://leetcode.com/problems/maximum-subarray-sum-with-length-divisible-by-k/)
