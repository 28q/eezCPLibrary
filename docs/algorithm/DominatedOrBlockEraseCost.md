---
title: 大きい隣接値がある点の単独削除と固定長削除による最小部分列復元費用
documentation_of: ../../daily/algorithm/DominatedOrBlockEraseCost.hpp
---

相異なる値の列に対し、隣接するより大きい値がある一点の削除と、長さ K の連続区間削除を許す。各操作の費用が異なるとき、指定部分列を残す最小費用を求める。

## API

`eez::daily::dominated_or_block_erase_cost(a,target,k,block,single)`

実現可能なら最少費用を返し、不可能なら nullopt。 $K>0$、費用は非負 int。左右端では存在する隣人だけを使う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N+M)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DominatedOrBlockEraseCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(dominated_or_block_erase_cost({5,2,8,4},{5,4},2,3,1)==3);
}
~~~

## 成立する理由

残す要素間の隙間を独立に消す。隙間の最大値を両側の残存値が支配できなければ一括削除が一回以上必要。最大を支える残りを温存して余分な要素を単独削除すれば、必要数以上の任意の一括回数を実現できる。

**関連問題：** [CF1380D](https://codeforces.com/contest/1380/problem/D)
