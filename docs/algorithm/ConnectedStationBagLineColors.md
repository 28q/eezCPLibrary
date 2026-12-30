---
title: 各ラベルが連結部分木を占めるときのラベル集合の最小彩色数
documentation_of: ../../daily/algorithm/ConnectedStationBagLineColors.hpp
---

## 問題

木の各駅に通過路線の集合があり、各路線の駅は連結している。同駅に存在する路線の色をすべて異ならせる最少色割当を求める。

## API

`ConnectedStationBagLineColors::solve(parent, m, bags)`。`parent` は根を `-1` とする親列、各駅の `bags` は異なる 0 始まり路線 ID。`Result{colors, line}` の色番号も 0 始まり。駅を一つも通らない路線も一色を受け取る。不連結な路線・重複 ID は例外。

## 計算量

総路線出現数を $L$、路線数を $M$、最大袋サイズを $K$ とする。時間 $O(N+M+L\log(K+1))$、空間 $O(N+M+L)$。

## なぜ正しいか

根に近い駅から見る。各路線の駅が連結なので、新しい袋で既に色のある路線は全て親にも現れ、その色は相異なる。残りの色を未彩色の路線に振れば最大の袋サイズだけで足り、その袋自身が下界になる。各路線で親に出現しない最上点が二つあれば入力は不連結。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ConnectedStationBagLineColors.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<int> p{-1,0,1};
    const std::vector<std::vector<int>> b{{0},{0,1},{1,2}};
    auto r=ConnectedStationBagLineColors::solve(p,3,b);
    assert(r.colors==2 && r.line[0]!=r.line[1] && r.line[1]!=r.line[2]);
}
~~~
{% endraw %}
