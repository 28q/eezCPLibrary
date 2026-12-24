---
title: 隣接二個ずつが異なる列へ最小費用で間引く
documentation_of: ../../daily/algorithm/WeightedUnequalPairRetention.hpp
---

位置別の削除単価をもつ列から、長さが偶数で各組 (0,1),(2,3),… の値が異なる部分列を残す。 最小削除費用と残す元添字列。

## API

`eez::daily::weighted_unequal_pair_retention(p,cost)`

同じ値でも組をまたぐ場合は可。空列も有効。長さ不一致は std::nullopt。N≤INT_MAX。

**計算量：** 相異値数 $U$ として $O(N\log N)$ 時間、$O(N+U)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/WeightedUnequalPairRetention.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,1,2};
    std::vector<std::uint32_t> c{5,1,4};
    auto a=weighted_unequal_pair_retention(p,c);
    assert(a && a->deleted_cost==1);
}
~~~

## 成立する理由

削除費用の最小化は残した重みの最大化に等しい。完成した全ペアの最適値と、最後のペアの一つ目だけを置いた状態をその値別に持つ。次に x を二つ目に使うなら、開いた状態のうち x 以外で最大の重みを選ぶ。辞書の最大または二番目だけを調べ、前駆対で最終列を復元できる。
