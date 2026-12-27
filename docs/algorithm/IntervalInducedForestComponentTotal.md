---
title: 連番駅が誘導する区画の連結成分数の総和
documentation_of: ../../daily/algorithm/IntervalInducedForestComponentTotal.hpp
---

## 問題

駅番号順の連続区間ごとにその駅間の道路だけを残す。元の道路網が森のとき、全区間の連結成分数の総和を求める。

## API

`IntervalInducedForestComponentTotal::solve(n, roads)` は `Result{total, by_right}`。`by_right[r]` は全ての $0\le l\le r$ に対する成分数和。0 始まり、非連結な森も可。総計が `uint64_t` を超えれば例外。

## 計算量

入力が森なら時間 $O(N\alpha(N))$、空間 $O(N)$。

## なぜ正しいか

各誘導部分グラフも森なので成分数は頂点数から辺数を引けばよい。右端を $r$ に延ばすと新頂点は $r+1$ 個の区間に加わり、新辺 $(u,r)$ は左端 $0,\ldots,u$ の区間だけに加わる。この差を右端順に累積する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IntervalInducedForestComponentTotal.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,2},{1,2}};
    auto r=IntervalInducedForestComponentTotal::solve(3,e);
    assert(r.total==7 && r.by_right[2]==3);
}
~~~
{% endraw %}
