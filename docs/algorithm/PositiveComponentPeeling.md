---
title: 正の連結区間全体からその最小値を引く
documentation_of: ../../daily/algorithm/PositiveComponentPeeling.hpp
---

非負列 P の正値の極大連続区間を一つ選び、区間内最小値を一斉に引いて Q にする。 必要な区間・各回の減算量と回数。

## API

`eez::daily::positive_component_peeling(p,q)`

元添字による [left,right)。不正・到達不能なら `std::nullopt`。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/PositiveComponentPeeling.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,1,4},q{0,0,3};
    auto a=positive_component_peeling(p,q);
    assert(a && a->size()==2 && a->front().amount==1);
}
~~~

## 成立する理由

操作後に最小値の場所が 0 になり、残りは左右に分裂する。異なる成分だけが独立に動ける。最小 Cartesian tree を作り、祖先によって既に引かれた量を持って反復走査する。区間全体の必要減算量が既減算量と等しければそこで停止。違うなら最小位置を目標 0 にできなければならず、正なら全体を一度だけ引く。最小がすでに 0 の節点は操作せず左右を分けるので、初期 0 や同率最小も扱える。
