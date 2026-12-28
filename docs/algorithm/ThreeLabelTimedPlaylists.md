---
title: 三種のラベルを連続させず、指定時間ちょうどの再生順を数える
documentation_of: ../../daily/algorithm/ThreeLabelTimedPlaylists.hpp
---

正の長さと三値の分類を持つ相異なる曲が与えられる。各曲を高々一度使い、同じ分類を隣にせずに並べる。 総時間が指定値に等しい列の数を指定法で返す（時間0は空列一つ）。

## API

`three_label_timed_playlists(tracks,time,mod)`。各組は(正の長さ,0〜2の分類)、$N\le20$。

~~~cpp
#include "daily/algorithm/ThreeLabelTimedPlaylists.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,unsigned>>a{ {1,0},{2,1},{2,0} };assert(three_label_timed_playlists(a,3)==2);
}
~~~

## 正当性と計算量

集合ごとに総時間を求め、その集合を使い切り各種類を最後にする列数を保持する。未使用曲を異なる分類の末尾につなぐ遷移は各非空列から末尾を除く逆操作と一対一。

時間 $O(N2^N)$、空間 $O(2^N)$。
