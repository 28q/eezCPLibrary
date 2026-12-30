---
title: 葉追加の各時点で木が二重心を持つために必要な最少追加頂点数
documentation_of: ../../daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp
---

## 問題

指定の親へ葉を増やして木を建築する。各段階で、重心を二つ持つ木にするための更なる最少増設数を求める。

## API

`extra(parent)`。頂点は新設順、根の番号は 0、非根の親は自身より小さい。単頂点段階も含む。

## 計算量

時間・空間 $O(N\log N)$。

## なぜ正しいか

二重心なら一本の辺で木を二等分できる。最も均等に近い辺は重心に接し、そこからの最大成分が $b$ 点なら小さい側に $n-2b$ 駅を足せばよい。葉を一つ加えた時に増えるのは一成分。そのサイズが過半数になる場合のみ、重心をその隣へ動かす。動いた直後の最大成分は元への方向。完成木上の部分木サイズを DFS 区間で追跡する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((GrowingTreeDoubleCentroidDeficit::extra({-1,0,0,0})==std::vector<int>{1,0,1,2}));
}
~~~
{% endraw %}
