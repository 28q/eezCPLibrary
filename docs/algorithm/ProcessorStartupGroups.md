---
title: 起動完了時刻の異なる並列枠に仕事を配る
documentation_of: ../../daily/algorithm/ProcessorStartupGroups.hpp
---

各処理器には起動完了時刻と並列実行枠数がある。各仕事は一つの枠で起動完了と同時に始まり、指定時間後に終わる。各枠は一仕事に限る。 全仕事の最終完了時刻が最小となる割当を返す。

## API

`assign_startup_slots(processors,durations)`。処理器は `(起動完了時刻,枠数)`。結果の `owner` は仕事順の処理器添字、`finish` は最終時刻。空の仕事列は時刻 0。枠不足なら `nullopt`。時刻・処理時間・枠数は非負32ビット。

~~~cpp
#include "daily/algorithm/ProcessorStartupGroups.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> proc{ {5,2},{8,1} }; std::vector<std::uint32_t> j{1,4,7};
    auto p=assign_startup_slots(proc,j); assert(p && p->finish==12);
}
~~~

## 正当性と計算量

使う枠は最も早く起動するものから埋めればよい。早い枠に短い仕事、遅い枠に長い仕事があるなら、二仕事を入れ替えても遅い方の終了時刻を超えない。よって早い枠から長い仕事を割り当てる。使わない枠を全展開する必要はない。

処理器数 $P$・仕事数 $N$ に対し時間 $O(P\log P+N\log N)$、空間 $O(P+N)$。
