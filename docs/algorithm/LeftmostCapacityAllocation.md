---
title: 要求ごとに収容可能な最も左の場所を選び残量を更新する
documentation_of: ../../daily/algorithm/LeftmostCapacityAllocation.hpp
---

残量のある場所が一列に並ぶ。要求が来るたびに、その量を一箇所で賄える最も左の位置を選び、そこから要求量を引く。

## API

`eez::daily::LeftmostCapacityAllocation(a); request(amount); remaining(i)`

成功時は割り当て位置。不足時は `nullopt` で残量は変更しない。 容量と要求は非負。負値は `invalid_argument`、不正な参照位置は `out_of_range`。空列への要求は不成功。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築時間・領域 $O(N)$、要求 $O(\log N)$、残量参照 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/LeftmostCapacityAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    LeftmostCapacityAllocation p({2,5,3}); assert(p.request(4)==1 && !p.request(4) && p.remaining(1)==1);
}
~~~

## 成立する理由

各節点に区間の最大残量を保存する。根が足りないなら全候補が失敗する。足りるときは左部分が要求以上なら左へ、そうでなければ右へと降りると実現可能な最左位置に着く。引き落とし後は祖先の最大を更新する。

**関連問題：** [CSES 1143](https://cses.fi/problemset/task/1143/)
