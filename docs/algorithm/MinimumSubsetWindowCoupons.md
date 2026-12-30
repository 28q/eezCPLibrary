---
title: 指定区間内の一点への単位加算で目標列を作る最小区間使用数
documentation_of: ../../daily/algorithm/MinimumSubsetWindowCoupons.hpp
---

使用回数1の指定区間群から一部を選び、各区間に含まれる任意の1点へ1を加える。目標列に一致する選択区間数を最小化する。 最少枚数分の元の券 ID。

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
