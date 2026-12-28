---
title: 根からの獲得額で一区間目から何駅分の運賃を払えるか
documentation_of: ../../daily/algorithm/RootRouteCreditPrefixFares.hpp
---

## 問題

木の辺に獲得額と運賃がある。根から各到着駅までの獲得額で、その道の先頭から何辺分の運賃を払えるかを求める。

## API

`RootRouteCreditPrefixFares::counts(parent,credit,fare)` で各親辺の非負の獲得額と運賃（`uint32_t`）を渡す。根の親は `-1`、根の二つの値は 0。運賃ゼロの辺も扱う。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

根からの獲得総額と運賃総額を累積しておく。深さ優先探索で現在の道の累積運賃だけを昇順配列として維持する。駅ごとに獲得総額を超えない最後の運賃位置を二分探索し、同額が続く場合も含め最長の辺数を求める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RootRouteCreditPrefixFares.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,1};
    std::vector<std::uint32_t> a{0,1,4},b{0,3,1};
    assert(RootRouteCreditPrefixFares::counts(p,a,b)==std::vector<int>({0,0,2}));
}
~~~
{% endraw %}
