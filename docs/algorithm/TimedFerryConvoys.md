---
title: 到着時刻付きFIFO列の容量制限付き往復スケジューリング
documentation_of: ../../daily/algorithm/TimedFerryConvoys.hpp
---

## 問題

出発岸に到着順に現れる車と、フェリーの定員・片道時間が与えられる。最終到着を最も早くし、その中で最少の便数で全車を対岸へ運ぶ。

## API

`timed_ferry_convoys(arrivals,capacity,crossing)` は最終到着時刻・各便の乗車範囲と出航時刻を返す。

到着は uint64_t の非減少列。フェリーは時刻0に出発岸から使用可能で、空船で戻る。各 trip は排他的な車列終端と出航時刻。定員0で車があれば nullopt。時刻が uint64_t を超えれば overflow_error。

## 計算量

$N$ は車両数、$K$ は便数。 時間 $O(N)$、領域 $O(K)$。

## なぜ正しいか

最後の便から順に空席へ前の便の末尾を移しても、後ろの便の最後の乗員は変わらず、前の便が遅くなることはない。従って先頭だけが端数、以降は満席という最少便数の区切りが最終時刻についても最適。各便は乗員が揃い空船が戻った最初の時刻に出す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TimedFerryConvoys.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> a{0,3,4};
    auto s=timed_ferry_convoys(a,2,2);assert(s && s->finish==6 && s->trips.size()==2);
}
~~~
{% endraw %}
