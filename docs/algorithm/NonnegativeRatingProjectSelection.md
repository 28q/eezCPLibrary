---
title: 前提点と正負の増減を持つ仕事から、無理なく完了できる最大件数を求める
documentation_of: ../../daily/algorithm/NonnegativeRatingProjectSelection.hpp
---

初期点が与えられ、各仕事は一度まで実行できる。開始時の点はその仕事の下限以上、実行後の点は非負でなければならない。 自由な順で完了できる最大件数を返す。

## API

`nonnegative_rating_project_selection(jobs,initial)`。組は(非負の前提点,符号付き得点変化)。$N\le5000$。

~~~cpp
#include "daily/algorithm/NonnegativeRatingProjectSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::int32_t>>a{ {1,4},{5,-3},{2,-2} };assert(nonnegative_rating_project_selection(a,1)==3);
}
~~~

## 正当性と計算量

非負増分の仕事は前提点順に可能なものを先に全て行える。負増分 $b$ の前提点を $r=\max(a,-b)$ と置く。二件の必要初期点を比較すると、$r+b$ の降順に交換しても必要点は増えない。以降は件数別に残せる最大点をDPする。

時間 $O(N\log N+L^2)$、空間 $O(N)$。$L$ は負増分の仕事数。
