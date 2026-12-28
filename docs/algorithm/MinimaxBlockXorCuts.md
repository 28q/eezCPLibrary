---
title: 指定本数に分割してブロック XOR の最大を最小化する
documentation_of: ../../daily/algorithm/MinimaxBlockXorCuts.hpp
---

32ビット非負整数列をちょうど $K$ 個の非空連続区間に分け、各区間の XOR の最大を最小化する。

## API

`eez::daily::minimax_block_xor_cuts(a,k)`

最適値 peak と各半開右端 ends。分割不能は nullopt、空列の0分割は最大0。

**計算量：** $O(KN^2)$ 時間、復元込みで $O(KN)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MinimaxBlockXorCuts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(minimax_block_xor_cuts({1,2,3},2)->peak==1);
}
~~~

## 成立する理由

最後の切れ目ごとに、前の最適値と最後の区間 XOR の大きい方を比較する。区間 XOR は累積値から定数時間で得られる。

**関連問題：** [LC3599](https://leetcode.com/problems/partition-array-to-minimize-xor/)
