---
title: 区間最小の全出現だけを 0 にする
documentation_of: ../../daily/algorithm/RangeMinimumErasure.hpp
---

非負列から区間を選び、その時点の最小値に等しい要素を全て 0 にして指定した列にする。 最短の区間・消す値。残す正の値を指定できる。

## API

`eez::daily::range_minimum_erasure(p,q)`

最小値の計算で 0 は除外しない。各目標は元の値か 0 のみ。範囲外・長さ不一致は `std::nullopt`。

**計算量：** グループ数を $G$ とすると $O(N+G\log(G+1))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RangeMinimumErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,1,2,1}, q(4);
    assert(range_minimum_erasure(p,q)->size()==3);
}
~~~

## 成立する理由

値 $h>0$ の二位置を同時に消すには、間に元から $h$ 未満の位置も、最終的に $h$ を残す位置も置けない。この境界で分かれる各グループに一手以上が必要。小さい値のグループから順に、その最初と最後を結ぶ区間を選べば、その区間の最小は依然 $h$ でグループ全体を消せる。単調スタックで開いている末尾グループを管理し、手順を値順に並べる。

**関連問題：** [LeetCode 3542](https://leetcode.com/problems/minimum-operations-to-convert-all-elements-to-zero/)（目標が全 0）
