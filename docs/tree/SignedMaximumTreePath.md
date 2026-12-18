---
title: 符号付き森の最大重みパス (SignedMaximumTreePath)
documentation_of: ../../daily/tree/SignedMaximumTreePath.hpp
---

頂点と辺に符号付き重みを持つ無向森に対し、重みの和が最大となる空でない単純パスを求める。

## 問題例

負の報酬や通行料のあるネットワークで、途中で戻らずに獲得できる最大利益を求める。

各頂点から子へ伸びる枝の上位2本を木 DP で求め、経路を復元する。

## API

`maximum_signed_tree_path(vertex_weight, edges)`: 頂点重み列と `TreeLengthEdge{u,v,length}` を受け取ります。
重み・長さともに負数を許します。頂点一つだけのパスも候補です。
`SignedTreePath{weight, vertices, edges}` は最大重みと、パスをたどる順の頂点列・辺番号列を返します。
辺番号は入力順についた $0$ 始まりの番号で、出力は番号順ではありません。同点なら一つを返す。端点番号順や辺数でのタイブレークは保証しない。
空の森は `nullopt`（辺が渡されれば端点を検査する）。範囲外の端点は `std::out_of_range`、自己ループ・平行辺・閉路は `std::invalid_argument`。部分経路の和は拡張精度で比較するので、非最適な経路の重みが `int64_t` に収まらなくてもよい。求めた最大値が `int64_t` に収まらないと `std::overflow_error`。
頂点一つだけのパスでは辺番号列が空。全頂点が負でも、空経路の重み $0$ を候補に足さない。

## 計算量

時間 $O(N+M)$、領域 $O(N+M)$。
頂点数を $N$、辺数を $M$ とします。C++20、AVX2 不要です。

```cpp
#include "daily/tree/SignedMaximumTreePath.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::int64_t> weights{3, -1, 5};
    const std::vector<TreeLengthEdge> edges{ {0, 1, 7}, {1, 2, -9} };
    assert(maximum_signed_tree_path(weights, edges)->weight == 9);
}
```
