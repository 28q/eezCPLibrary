---
title: 両端から取った合計を指定値に合わせる
documentation_of: ../../daily/algorithm/EndRemovalTargetSum.hpp
---

符号付き整数列 P の左端または右端を順に消し、消した値の総和をちょうど X にする。 最少削除の左端個数と右端個数。

## API

`eez::daily::end_removal_target_sum(p,target)`

X も負でよい。空の除去・全除去とも可。不能なら std::nullopt。N≤INT_MAX。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EndRemovalTargetSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,1,4,2,3};
    auto a=end_removal_target_sum(p,5);
    assert(a && a->left_count==0 && a->right_count==2);
}
~~~

## 成立する理由

削除後には一つの連続区間だけが残り、その和は全和から X を引いた値。残す区間を最長化すれば削除回数が最少になる。各右端で必要な接頭辞和の最早位置を辞書から引く。負数が混在しても二分探索やスライドの単調性を仮定しない。
