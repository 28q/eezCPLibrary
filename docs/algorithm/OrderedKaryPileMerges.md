---
title: 連続 K 項を和1項に縮約する最小費用
documentation_of: ../../daily/algorithm/OrderedKaryPileMerges.hpp
---

正整数列のちょうど K 項の連続区間をその総和1項に置換できる。各操作の費用をその総和とし、指定列に変換する最小費用を求める。 最小総費用と元区間による合流順。

## API

`eez::daily::ordered_kary_pile_merges(p,q,k,block_limit)`

K≥2。正の質量により目標各山に対応する元区間は一意。各区間長の DP 上限は既定 400、絶対上限 20000。上限超過は `std::length_error`、費用型の超過は `std::overflow_error`、不正・不能は `std::nullopt`。

**計算量：** 目標群の長さを $s_j$ として $O(N+M+\sum_j(s_j^2+s_j^3/(K-1)))$ 時間、$O(N+\max_j s_j^2)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedKaryPileMerges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,2,3,4,5},q{15};
    auto a=ordered_kary_pile_merges(p,q,3);
    assert(a && a->cost==21 && a->merges.size()==2);
}
~~~

## 成立する理由

長さ $s$ の区間は最少で $1+(s-1)\bmod(K-1)$ 山に縮む。区間 DP では一山に縮む左区間（長さが $1\bmod(K-1)$）と残りを試す。最終的に一山にできる場合だけ、最後に $K$ 山がそろったところで区間和を一度足す。どの順序解も最後の部分合流をこのように切り分けられる。さらに目標の境界を越す合流は元へ戻せないので、目標群は別々に最適化できる。
