---
title: 位置別の跳躍幅と着地後強制遷移の最短到達回数
documentation_of: ../../daily/algorithm/JumpAndSlideDepthItinerary.hpp
---

## 問題

深さごとに上へ跳べる距離と着地後に滑り戻る距離が与えられる。底から地表までの最少跳躍数と、その着地点列を求める。

## API

`JumpAndSlideDepthItinerary::shortest(up,slip)` は `optional<vector<int>>` を返す。各配列は深さ $0,\ldots,N$ を添字とし、地表 `0` の両値は 0。深さ $i$ から $[i-up_i,i]$ に着地し、その深さ $j$ から $slip_j$ だけ下る。出力は滑る前の深さ列。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

滑り終えた深さを状態とする幅優先探索を行う。未展開の着地点を順序集合に持ち、跳べる区間内の着地点だけを取り除いて展開する。着地点ごとの滑り先は一定で最初の発見が最短なので、以降に同じ着地点を試す必要はない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/JumpAndSlideDepthItinerary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> up{0,0,2,2},slip{0,1,1,0};
    auto p=JumpAndSlideDepthItinerary::shortest(up,slip);
    assert(p && *p==std::vector<int>({1,0}));
}
~~~
{% endraw %}
