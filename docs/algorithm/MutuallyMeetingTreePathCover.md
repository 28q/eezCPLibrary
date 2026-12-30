---
title: 木の全辺を互いに交差する単純路に分解する構成
documentation_of: ../../daily/algorithm/MutuallyMeetingTreePathCover.hpp
---

## 問題

木の全辺を単純路に重複なく分解し、どの二つの路線も共通の駅を持つようにできるか判定し、一例を返す。

## API

`mutually_meeting_tree_path_cover(parent)`。各路線は少なくとも 1 辺を含む。1 駅の場合は空の分解。路線数の最小化は要求しない。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

木の部分木は、どの二つも交われば全てに共通する頂点を持つ。例えば各路線の根に最も近い頂点のうち最も深いものは全路線上にある。その共通駅を除いた各枝は一本の路線でしか訪れられず、枝の中に再分岐は許されない。よって次数 3 以上の頂点は高々一つ。逆にその形なら共通駅から各葉へ路線を引けば全辺を分解できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MutuallyMeetingTreePathCover.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto q=mutually_meeting_tree_path_cover({-1,0,0,0});
    assert(q && q->size()==3);
}
~~~
{% endraw %}
