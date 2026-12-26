---
title: 優先度付きサーバーに待機タスクを到着順で割り振る
documentation_of: ../../daily/algorithm/WeightedFifoServerDispatch.hpp
---

## 問題

到着時刻と処理時間を持つタスク列およびサーバーの重みが与えられる。タスクを捨てずに到着順で処理し、空きサーバーのうち重み・番号が最小のものを選んだ担当と開始時刻を求める。

## API

`weighted_fifo_dispatch(weights,jobs)` で `jobs` は非負32ビットの `(arrival,duration)` の時刻非降順列。重みが同じなら小さい番号、同時到着は入力順。処理時間0は同時刻に完了する。各件に `{server,start}` を返す。サーバーは1台以上。

## 計算量

サーバー数 $S$、タスク数 $N$ について $O((N+S)\log(S+1))$ 時間、$O(N+S)$ 領域。

## なぜ正しいか

使用中集合を完了時刻順、空き集合を指定優先度順で保持する。先頭タスクは到着時刻と先行タスクの開始時刻の両方より前には開始できない。この時刻で全台使用中なら、最初の完了時刻にだけ時計を進めればよい。同時刻に空く全台を戻してから選ぶ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WeightedFifoServerDispatch.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> w{3,1};
    std::vector<std::pair<std::uint32_t,std::uint32_t>> jobs{{0,5},{0,4},{1,2}};
    auto a=weighted_fifo_dispatch(w,jobs);
    assert(a[0].server==1 && a[2].server==0 && a[2].start==4);
}
~~~
{% endraw %}
