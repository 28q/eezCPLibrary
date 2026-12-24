---
title: 左の +1・−1 を使って右の要素を動かす
documentation_of: ../../daily/algorithm/SignedLeftDonorPlan.hpp
---

左にある値 +1 または −1 を一つ選び、右側の要素に加えて目標列へ変える。 最短の donor・変更先・符号・反復数。

## API

`eez::daily::signed_left_donor_plan(p,q)`

入力と目標の値は −1,0,1 のみ。donor は変更しない。長さ違い・範囲外・不能は `std::nullopt`。

**計算量：** $O(N)$ 時間、出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SignedLeftDonorPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,1,0}, q{-1,0,1};
    auto a=signed_left_donor_plan(p,q);
    assert(a && a->size()==2 && a->front().from==1);
}
~~~

## 成立する理由

ある位置の左側に元から +1 がなければ、その接頭辞には一度も +1 が出現せず、その位置は増やせない。減少も同様。一方、元から必要符号の donor があれば、右端から直すことで donor の元の値を使い続けられる。各位置の差の絶対値だけ操作するので最短。

**関連問題：** [CF 1333B: Kind Anton](https://codeforces.com/problemset/problem/1333/B)
