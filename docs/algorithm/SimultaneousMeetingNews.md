---
title: 時刻付き無向辺による同時刻連鎖を許した情報伝播の最早時刻
documentation_of: ../../daily/algorithm/SimultaneousMeetingNews.hpp
---

## 問題

時刻付きの二者面会で既知の知らせは即時に伝わり、同じ時刻の別の面会にも引き継げる。各人の初受領時刻を求める。

## API

`meeting_news(n,events,initial)`。非負時刻の `NewsMeeting{a,b,time}` と、時刻 0 に既知の人を渡す。各人の初受領時刻を返し、届かなければ `nullopt`。同時刻で面会を連鎖してよい。

## 計算量

面会数を $M$ として時間 $O(N+M\log M)$、空間 $O(N+M)$。

## なぜ正しいか

時刻ごとに参加者だけの一時グラフを作る。ある人に知らせが新たに届く必要十分条件は、その連結成分がその時点の既知者を含むこと。次の時刻へは既知かどうかだけを残し、面会辺を持ち越さない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SimultaneousMeetingNews.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<NewsMeeting> e{{2,3,5},{1,2,5},{3,4,4}};std::vector<int>s{1};
    auto d=meeting_news(5,e,s);assert(d[3]==5 && !d[4]);
}
~~~
{% endraw %}
