---
title: 列の順序制約の最大接頭辞を満たす辞書順最小トポロジカル順序
documentation_of: ../../daily/algorithm/PriorityPrefixServiceLineup.hpp
---

## 問題

駅番号列で与えられた複数の処理順条件が優先順に並ぶ。矛盾せず採用できる先頭条件の最大数と、その条件を守る辞書順最小の全駅処理順を求める。

## API

`solve(n, observations)` の各条件列 `[a,b,c,…]` はこの順に処理する条件一組を表す。重複駅を同一条件に指定すればその条件は矛盾。駅は 0 始まり。返り値 `{prefix,order}`。

## 計算量

条件数を $M$、全条件列の総長を $L$ とすると時間 $O((N+L+M)\log M+N\log N)$（$N,M\ge2$）、空間 $O(N+L)$。

## なぜ正しいか

各条件列は隣接駅間の有向辺だけで表せる。一度閉路が生じると、その後に条件を追加しても解消しない。閉路を生まない最大接頭辞を二分探索し、最後の一回だけ入次数ゼロの最小駅を取り続ければ辞書順も満たす。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PriorityPrefixServiceLineup.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<int>> a{{0,1,2},{3,1},{2,3,0}};
    auto r=PriorityPrefixServiceLineup::solve(4,a);assert(r.prefix==2 && r.order[1]==3);
}
~~~
{% endraw %}
