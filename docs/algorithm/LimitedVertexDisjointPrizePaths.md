---
title: 重複しない高々 K 本の木上行程で回収する駅価値
documentation_of: ../../daily/algorithm/LimitedVertexDisjointPrizePaths.hpp
---

## 問題

駅に価値を持つ木から、共通駅のない単純路を高々 K 本選ぶ。通過する全駅の価値の総和の最大値を求める。

## API

`LimitedVertexDisjointPrizePaths::solve(parent, value, k)`。符号付き32 bitの駅価値。頂点一個の路も可。負の駅を避けて一つも選ばないこともできる。本数上限は小さい場合を想定。

## 計算量

$K=\min(k,N)$ に対して時間 $O(NK^2)$、空間 $O(NK)$。$k=0$ では入力確認のみ。

## なぜ正しいか

選んだ駅と使う辺が作る森の各点の次数を 2 以下にすれば、各成分は単純路（一点も可）。部分木の路数と、根の状態（未使用または次数 0,1,2）ごとの最大価値を持つ。親子辺を使う場合だけ二つの路を一本に併合し、両端の次数上限を守る。この二択であらゆる路集合を重複なく評価できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LimitedVertexDisjointPrizePaths.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<int> p{-1,0,0,0};const std::vector<std::int32_t> a{2,3,5,7};
    assert(LimitedVertexDisjointPrizePaths::solve(p,a,1)==14 && LimitedVertexDisjointPrizePaths::solve(p,a,2)==17);
}
~~~
{% endraw %}
