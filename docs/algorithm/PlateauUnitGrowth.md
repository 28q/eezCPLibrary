---
title: 同じ高さの極大区間を一段ずつ持ち上げる
documentation_of: ../../daily/algorithm/PlateauUnitGrowth.hpp
---

整数列 P の極大な等値区間を一つ選んで全要素に 1 を加え、Q に一致させる。 最小手数。

## API

`eez::daily::plateau_unit_growth(p,q)`

不可能なら `std::nullopt`。全手数が uint64_t に収まらなければ `std::overflow_error`。

**計算量：** $O(N)$ 時間、$O(1)$ 補助空間。

## 使用例

~~~cpp
#include "daily/algorithm/PlateauUnitGrowth.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,2,0},q{3,3,3};
    assert(plateau_unit_growth(p,q)==5);
}
~~~

## 成立する理由

合体した隣接二点は分離できず、隣の高さの大小は反転できない。Q の高さが違う境界では P でも同じ向きの厳密な大小が必要。Q の等値区間を目標の高い順に処理すれば外側には合体しない。目標 H の区間を低い高さから一層ずつ積む。各層 h で初期高さが h 以下の場所の連結成分数だけ操作が必要であり、低い順ならちょうどそれだけで足りる。全層の和は $H-P_l+\sum_{i=l+1}^{r-1}\max(0,P_{i-1}-P_i)$。
