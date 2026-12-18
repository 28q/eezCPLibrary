---
title: 色ごとの木のパス数 (TreePathColorCounts)
documentation_of: ../../daily/tree/TreePathColorCounts.hpp
---

各頂点に色が付いた森が与えられる。各色について、その色の頂点を一つ以上含む単純パスの数を求める。

## 問題例

各色の頂点を少なくとも一度通るパスの数をまとめて求める。[ABC163 F](https://atcoder.jp/contests/abc163/tasks/abc163_f) と同様に、両端を入れ替えたパスは区別しない。

## API

- `tree_path_color_counts(color,edges,color_count,include_singletons=true)`: 出力の `c` 番目が色 `c` を含むパスの数。色は `0..color_count-1`。現れない色の件数は $0$ で、空の森でも結果の長さは `color_count`。
- `include_singletons` が真なら頂点一つのパスも数える。一つのパスに同じ色が複数回出現しても、その色への加算は一回。
- 無向森を渡す。連結成分をまたぐパスは存在しない。自己ループや多重辺を含む閉路、負の色数は `std::invalid_argument`。範囲外の色 ID・辺端点は `std::out_of_range`。

## 計算量

時間 $O(N+C)$、領域 $O(N+C)$。
$N$ は頂点数、$C$ は色数です。 C++20、AVX2 不要です。

色ごとに、その色を消して残る連結成分のパス数を全体から引く。一度の DFS で各色の遮断済み部分木のサイズを管理し、残る各成分の大きさを得る。

```cpp
#include "daily/tree/TreePathColorCounts.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<int> colors{0,1,0};
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2} };
        const std::vector<long long> expected{5,4,0};
        assert(tree_path_color_counts(colors,edges,3) == expected);
}
```
