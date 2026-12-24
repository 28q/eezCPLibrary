---
title: 窓内の好きな点を 1 増やす券を最少枚数選ぶ
documentation_of: ../../daily/algorithm/MinimumSubsetWindowCoupons.hpp
---

一回限りの区間券から必要なものを選び、それぞれの区間で任意の点を 1 増やして目標列を作る。 最少枚数分の元の券 ID。

## API

`eez::daily::minimum_subset_window_coupons(p,q,coupons)`

各券の [left,right) 内では、位置ごとに使うか独立に選べる。長さ違い・範囲外の区間・不能は `std::nullopt`。

**計算量：** 券数 $M$ として $O(N+M\log(M+1))$ 時間、$O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MinimumSubsetWindowCoupons.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(3),q{1,2,1};
    std::vector<SubsetWindowCoupon> c{ {0,2},{1,3},{0,1} };
    assert(minimum_subset_window_coupons(p,q,c)->size()==2);
}
~~~

## 成立する理由

左から不足 $Q_i-P_i$ を見る。すでに選んだ券のうち現在を覆うものが足りないとき、未使用で現在を覆う券のうち終点が最も右のものを取る。どの最適解も現在の不足を埋める券を必要とし、その券をより長く右に届く券に交換しても、今後のどの位置の被覆も減らない。すでに処理した位置は貪欲が確保した券だけで覆える。
