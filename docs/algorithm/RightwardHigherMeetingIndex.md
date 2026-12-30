---
title: 右方向の厳密増加値への移動で二始点から共通到達する最左位置
documentation_of: ../../daily/algorithm/RightwardHigherMeetingIndex.hpp
---

列の各位置から、自分より右かつ値が厳密に大きい位置に何度でも移れる。二つの出発位置から共に到達できる最左位置を、値の一点変更も許して求める。

## API

`eez::daily::RightwardHigherMeetingIndex(a); set(i,h); meet(i,j)`

到達可能な最左の添字。不可能なら -1。同じ位置から出発すればそこが答え。 高さは任意の int、添字は 0 始まり。出発点にとどまる選択もある。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$、更新・照会 $O(\log N)$、空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/RightwardHigherMeetingIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RightwardHigherMeetingIndex p({6,4,8,5,2,7}); assert(p.meet(0,3)==5); p.set(3,9); assert(p.meet(0,3)==3);
}
~~~

## 成立する理由

跳躍に距離制限がないので、出発点より右の高い位置には直接移れる。右側の出発点で出会えなければ、両方より高い最初の位置を区間最大木で探す。

**関連問題：** [LC2940](https://leetcode.com/problems/find-building-where-alice-and-bob-can-meet/)
