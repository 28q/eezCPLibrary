---
title: 環状に渡す品物を各都市が初めて受け取る時刻
documentation_of: ../../daily/algorithm/FirstCircularRelayTimes.hpp
---

## 問題

都市ごとの外部配達時刻と時計回りの転送時間から、各都市が最初の品を受け取る時刻を求める。

## API

`first_circular_relay_times(delivery,forward)`。`delivery[i]` は外部から初めて品が来る `uint64_t` 時刻、`forward[i]` は次都市へ届ける非負時間。空環なら空列。

## 計算量

時間 $O(N)$、出力以外の空間 $O(1)$。

## なぜ正しいか

初受領を生む品は、いずれかの都市で供給されてから時計回りに高々 $N-1$ 辺を進む。非負なので周回する理由はない。全辺の緩和を円周順に二度行えば、番号境界をまたぐ経路を含むすべての候補が伝わる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FirstCircularRelayTimes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> t{20,20,1},s{2,3,5};
    assert((first_circular_relay_times(t,s)==std::vector<std::uint64_t>{6,8,1}));
}
~~~
{% endraw %}
