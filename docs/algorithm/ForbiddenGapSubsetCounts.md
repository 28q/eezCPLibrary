---
title: 値の差がちょうど指定値になる二品を含まない部分集合の数を求める
documentation_of: ../../daily/algorithm/ForbiddenGapSubsetCounts.hpp
---

符号付き整数の袋から一部の添字を選ぶ。選ばれた異なる添字の値の絶対差が $K$ と等しくなってはならない。 条件を満たす非空の選択数を正確に返す。

## API

`forbidden_gap_subset_count(a,k)`。32ビット整数を63個まで扱い、$K$ は非負32ビット。添字が違えば別の選択。

~~~cpp
#include "daily/algorithm/ForbiddenGapSubsetCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{-2,0,2}; assert(forbidden_gap_subset_count(a,2)==4);
}
~~~

## 正当性と計算量

正の $K$ では同じ余りの値を昇順に連ねる。隣接値の差が $K$ の場所だけ同時採用禁止で、各値の重複数 $f$ からの非空選択は $2^f-1$ 通り。直前値の採用・不採用に分けたパスDPを行う。$K=0$ は各値の添字を0本または1本選ぶ。最後に空集合を引く。

時間 $O(N\log N)$、空間 $O(N)$。
