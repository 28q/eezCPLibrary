---
title: 最小和の隣接対を左優先で縮約する
documentation_of: ../../daily/algorithm/LeftmostMinSumContractions.hpp
---

和が最小の隣接二要素を一個の和に縮める。同点なら最左の対を選び、指定した列を経由するかを判定する。 唯一の縮約列。各手を元の隣接区間で記録。

## API

`eez::daily::leftmost_min_sum_contractions(p,q)`

P は int、Q は int64_t の列。負数可、空でない列を長さ 0 にはできない。目標長に達した時に完全一致しなければ `std::nullopt`。N≤INT_MAX。

**計算量：** $O(N\log(N+1))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LeftmostMinSumContractions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,1,1,3};
    std::vector<std::int64_t> q{5,3};
    auto a=leftmost_min_sum_contractions(p,q);
    assert(a && a->size()==2 && a->front().left==1);
}
~~~

## 成立する理由

各生存区間を元の左端で識別し、隣接関係を双方向リストで持つ。候補を (和,元左端) 順のヒープに置くと同点規則も一致する。合体の両端の世代番号と隣接関係を確認して古い候補を捨て、更新された高々二辺だけを再登録する。
