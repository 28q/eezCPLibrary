---
title: 木のパス上の部分集合 XOR 基底 (StaticTreePathXorBasis)
documentation_of: ../../daily/tree/StaticTreePathXorBasis.hpp
---

各頂点に非負整数が書かれた木と頂点対が与えられる。二頂点間のパスから部分集合を選んで作れる XOR の集合を求める。

## 問題例

パス上の頂点を任意個選ぶ。指定値を作れるか、XOR の最大値はいくつか、異なる値の昇順で何番目かを答える。

## API

- `StaticTreePathXorBasis<Word>(values,edges,root=0,stride=16)`: `values[v]` は頂点値。`Word` は cv 修飾のない符号なし整数型（`bool` を除く）、`stride` は正。入力は連結な無向木。値も辺も空なら `root=0` で構築できます。
- `query(u,v)`: 両端点を含むパスの `XorBasis<Word>` を返す。範囲外の端点は空の木でも `std::out_of_range`。`contains(x)`、`rank()`、`minimum(seed)`、`maximum(seed)`、`kth(seed,k)` を利用できる。
- 空部分集合を含む。`seed` は全ての結果に XOR する初期値。`kth` は異なる値を昇順に数えた 0 始まりの順位。更新は扱わない。

## 計算量

構築 $O(NB)$、クエリ $O(B^2+BS+\log N)$、領域 $O(N+B(1+N/S))$。
$N$ は頂点数、$B$ は整数型のビット幅、$S$ は `stride`。$S$ が大きいほど保存基底の数が減り、クエリで再挿入する頂点が増えます。 C++20、AVX2 不要です。

根から各端点への情報を深さ優先の XOR 基底として持ち、LCA より手前の行を除いて合成する。深さと部分木の高さで保存点を間引き、その間の値だけを再挿入する。

```cpp
#include "daily/tree/StaticTreePathXorBasis.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<unsigned> values{3,5,3};
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2} };
        const StaticTreePathXorBasis<unsigned> index(values,edges);
        const auto a = index.query(0,2);
        assert(a.rank() == 2 && a.contains(6) && a.maximum() == 6);
}
```
