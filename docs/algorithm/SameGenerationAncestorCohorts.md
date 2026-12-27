---
title: 同じ世代で指定代数の祖先を共有する駅の数
documentation_of: ../../daily/algorithm/SameGenerationAncestorCohorts.hpp
---

## 問題

親を高々一つ持つ森で、駅 v と k 代前の祖先が等しい同世代の別の駅を数える。該当する祖先がなければ 0 とする。

## API

`SameGenerationAncestorCohorts(parent)` で親が `-1` の各根を持つ森を構築。`count(v,k)` は `k` 代前が存在しなければ 0。`k=0` も 0。0 始まりの駅を使う。

## 計算量

構築時間・空間 $O(N\log N)$、照会 $O(\log N)$。

## なぜ正しいか

k 代前の点を二分累乗で求める。該当点と同世代かつその祖先の部分木に含まれる点だけが候補なので、深さ別の DFS 番号列に対して部分木区間の個数を二分探索し、自分を一つ引く。森を結ぶ仮想根を実祖先としない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SameGenerationAncestorCohorts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    SameGenerationAncestorCohorts f(std::vector<int>{-1,0,0,-1});
    assert(f.count(1,1)==1 && f.count(1,2)==0);
}
~~~
{% endraw %}
