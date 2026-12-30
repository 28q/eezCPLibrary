---
title: 木の辺一端付け替えで重心になれる全頂点
documentation_of: ../../daily/algorithm/SingleRewireCentroidCandidates.hpp
---

## 問題

木の道路を高々 1 本だけ差し替えて再び木にする。各駅を重心にできるかを一括判定する。

## API

`single_rewire_centroid_candidates(parent)`。重心は「除いた後の全成分サイズが $\lfloor N/2\rfloor$ 以下の頂点」。操作 0 回も可。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

候補駅の隣接方向で上限を超える成分は高々一つ。そこから上限以下のまとまりを 1 辺で外し候補駅へ付け直せばよい。各有向辺について、その先側に含まれ、辺 1 本で分けられる上限以下の最大部分を全方位 DP で求める。方向全体が小さければその全体、そうでなければ隣の方向の最大値。重すぎる方向からその最大値を引いて上限に届くかを判定する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SingleRewireCentroidCandidates.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((single_rewire_centroid_candidates({-1,0,0,0,0,0})==std::vector<int>{1,0,0,0,0,0}));
}
~~~
{% endraw %}
