---
title: 処理器を二分する操作を許す最短並列スケジューリング
documentation_of: ../../daily/algorithm/SplittingWorkerBlocks.hpp
---

最初の作業者は 1 人。人は $S$ 時間で 2 人になるか、未着手の工区 1 つに入って指定時間施工し終了する。 全工区が終了する最小時刻を求める。

## API

`split_worker_finish(times,split)` は64ビットの時刻。空なら 0。時間は非負32ビット。

~~~cpp
#include "daily/algorithm/SplittingWorkerBlocks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,2,3}; assert(split_worker_finish(a,1)==4);
}
~~~

## 正当性と計算量

分身を内部節、各工区を葉とする全二分木を考える。葉の終了時刻は深さ $d$ と工期 $t$ に対して $dS+t$。最深の兄弟 2 葉に最短の 2 工期を交換しても最大値は増えない。兄弟を 1 葉として縮約した工期は $S+\max(t_1,t_2)$。これを反復する。

時間 $O(N\log N)$、空間 $O(N)$。
