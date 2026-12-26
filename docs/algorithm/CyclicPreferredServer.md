---
title: 順繰りに指名されるサーバーが満員なら依頼を破棄する
documentation_of: ../../daily/algorithm/CyclicPreferredServer.hpp
---

## 問題

依頼ごとの指名番号から巡回順で最初の空きサーバーが処理、全員ビジーなら破棄。担当と処理回数を求める。

## API

`cyclic_preferred_servers(k,arrival,duration)` は `CyclicDispatch{assignment,counts}`。`uint64_t` の到着時刻は非減少で、同時刻は入力順。 $i$ 番目は $i\bmod k$ から探す。`-1` は満員。終了時刻が表現範囲外なら `overflow_error`。

## 計算量

依頼数 $N$ として時間 $O((N+K)\log(K+1))$、空間 $O(N+K)$。

## なぜ正しいか

処理中のサーバーは終了時刻順のヒープ、待機中は番号順の集合に保つ。先に終了時刻以下のサーバーをすべて戻すと、指名以上の最小番号、なければ集合の先頭がちょうど巡回順の候補。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CyclicPreferredServer.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{0,0,0,1},d{3,1,1,2};
    auto x=cyclic_preferred_servers(2,a,d);assert((x.assignment==std::vector<int>{0,1,-1,1}));
}
~~~
{% endraw %}
