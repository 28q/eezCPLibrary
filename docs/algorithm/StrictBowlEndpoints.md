---
title: 両端が全内点より高い区間を列挙する
documentation_of: ../../daily/algorithm/StrictBowlEndpoints.hpp
---

整数列から長さ3以上で両端の低い方が全内点の最大値を狭義に上回る区間を列挙する。

## API

`eez::daily::strict_bowl_endpoints(a)`

(左端,半開右端) を右端昇順に返す。同値の高さも許す。

**計算量：** $O(N)$ 時間・空間。出力も $O(N)$ 件。

## 使用例

~~~cpp
#include "daily/algorithm/StrictBowlEndpoints.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(strict_bowl_endpoints({2,5,3,1,4}).size()==2);
}
~~~

## 成立する理由

右から加わる一点から見える点は、減少スタックの低い頂点に続き、最初の同値または高い頂点まで。同値の点はそれ以前に対する遮蔽物なので必ずそこで打ち切る。

**関連問題：** [LC3676](https://leetcode.com/problems/count-bowl-subarrays/)
