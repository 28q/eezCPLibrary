---
title: 指定担当者では処理時間 1、他では 2 の最短並列スケジューリング
documentation_of: ../../daily/algorithm/SpecialistJobReassignment.hpp
---

仕事にはそれぞれ一人の専門担当者がいる。自分の仕事は 1 時間、それ以外の人の仕事は 2 時間かかり、各人は同時に一つだけ作業できる。 全仕事を終える最短時間を求める。

## API

`minimum_specialist_makespan(own)`。各人の担当件数を与え、時間は `uint32_t`。空配列なら 0。人数は32ビット範囲内。

~~~cpp
#include "daily/algorithm/SpecialistJobReassignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> own{5,0,0};
    assert(minimum_specialist_makespan(own)==3);
}
~~~

## 正当性と計算量

完了時刻 $t$ を決める。他人に任せつつ別の仕事を引き受ける人がいれば、自分の仕事を優先するよう交換でき、必要時間は増えない。自分の仕事が $t$ 件を超える人の超過分は他人が担当する必要があり、空きが $r$ 時間の人は $\lfloor r/2\rfloor$ 件まで代行できる。供給と需要の比較が必要十分。

人数 $N$、担当数最大 $A$ として時間 $O(N\log(A+2))$、追加空間 $O(1)$。
