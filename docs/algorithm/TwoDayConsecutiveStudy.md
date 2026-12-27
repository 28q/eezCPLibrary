---
title: 1時間・2時間・3時間…の異なる教材を二日の予算で最多数選ぶ
documentation_of: ../../daily/algorithm/TwoDayConsecutiveStudy.hpp
---

教材 $i$ は正整数 $i$ 時間を要し、一冊を二日に分けることはできない。二日それぞれの時間上限が与えられる。 読める最大冊数を達成する、重複しない二日分の教材番号を返す。

## API

`two_day_consecutive_study(day1,day2)`。各時間上限は $10^9$ まで。

~~~cpp
#include "daily/algorithm/TwoDayConsecutiveStudy.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=two_day_consecutive_study(4,2); assert(z.first.size()+z.second.size()==3);
}
~~~

## 正当性と計算量

次に $k$ 冊を読み切るための最小時間は $k(k+1)/2$。この合計が予算合計以下の最大 $k$ を取り、$1,\ldots,k$ を割り当てる。これらの整数の部分和では0から総和までのすべての時間が作れ、大きい番号から一日目の目標残量に入るものを選べばよい。

回答冊数 $K$ に対して時間 $O(K+1)$、出力以外の空間 $O(1)$。
