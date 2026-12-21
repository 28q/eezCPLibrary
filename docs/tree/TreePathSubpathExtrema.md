---
title: パス更新に対応する木の最大・最小部分パス和 (TreePathSubpathExtrema)
documentation_of: ../../daily/tree/TreePathSubpathExtrema.hpp
---

頂点に値を持つ木が与えられる。パス上の値を一括代入または符号反転しながら、指定パスに含まれる空でない連続部分パスの和の最大値・最小値を求める。

## 問題例

経路上の得点を区間ごとに更新し、指定された始点から終点までの中で、途中の連続区間だけを選んだときの最大・最小得点と区間の両端を求める。

## API

- `TreePathSubpathExtrema(values,edges,root=0)`: 各頂点の値を持つ無向木を構築する。
- `assign(u,v,value)` は両端を含むパス全体に同じ値を代入。`negate(u,v)` はパス全体を符号反転する。
- `query(u,v)`: パス全体の `total` と、空でない部分パスの `minimum,maximum`。それぞれ `sum,first,last` を持ち、端点は `u` から `v` へたどる順。複数の最適区間から一つを返す。
- 各値の絶対値は `value_bound() == LLONG_MAX / max(1,N)` 以下。代入ではこの範囲を検査する。空の木は構築できるがパスクエリは不可。

## 計算量

構築 $O(N)$、更新・取得 $O(\log^2 N)$、領域 $O(N)$。

頂点数 $1$ 以下では、構築と有効な各操作の時間・領域は定数。
$N$ は頂点数です。 C++20、AVX2 不要です。

heavy-light 分解でパスを順序付きの区間に分ける。セグメント木に最大・最小の接頭区間、接尾区間、内部区間を持たせ、逆向きに読む区間は端点を反転して結合する。

```cpp
#include "daily/tree/TreePathSubpathExtrema.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<long long> values{-3,5,-1,4};
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2}, {2,3} };
        TreePathSubpathExtrema x(values,edges);
        assert(x.query(3,0).maximum.sum==8);
        x.assign(1,2,-4);
        assert(x.query(0,3).minimum.sum==-11);
        x.negate(0,2);
        assert(x.query(0,3).maximum.sum==15);
}
```
