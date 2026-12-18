---
title: 距離行列からの重み付き木の復元 (AdditiveTreeReconstruction)
documentation_of: ../../daily/tree/AdditiveTreeReconstruction.hpp
---

ラベル付き頂点どうしの整数距離行列が与えられる。この距離をすべて実現する非負長さ付きの木を、必要に応じて補助頂点を追加して求める。

## 問題例

観測地点どうしの距離だけが与えられたとき、観測していない分岐点を含む木状ネットワークを復元する。

## API

- `reconstruct_additive_tree(distance)`: 正方の `int64_t` 行列を渡す。正方でも、負の距離・非対称・対角の非零があれば `nullopt`。
- 実現可能なら `AdditiveTree{vertex_count,edges}`、不可能なら `nullopt`。ラベル付き頂点は入力順の ID を保ち、補助頂点はその後の ID を使う。
- 各 `AdditiveTreeEdge{u,v,twice_length}` は実際の辺長の 2 倍を `uint64_t` で保持する。奇数値は半整数の長さを表す。
- 距離 0 の別ラベルも許し、長さ 0 の辺で表せる。ラベル付き頂点が葉である、あるいは補助頂点が最少であるとは限らない。
- 空行列では頂点数 $0$・辺列が空の解。行列の形が正方でなければ `std::invalid_argument`。

## 計算量

時間 $O(N^2)$、追加領域 $O(N)$。
$N$ はラベル付き頂点数です。なお木距離は [Buneman の四点条件](https://homepages.inf.ed.ac.uk/opb/homepagefiles/phylogeny-scans/manuscripts.pdf) を満たします。本実装は木を構成して、その距離が入力に一致することまで確かめます。 C++20、AVX2 不要です。

根を固定してラベルを一つずつ挿入する。新点の根からの距離と既存点への距離から、根と既存点を結ぶ道への射影を求め、最も深い射影に枝をつなぐ。最後に全距離を照合する。

```cpp
#include "daily/tree/AdditiveTreeReconstruction.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::vector<std::int64_t>> distance{ {0, 1, 1}, {1, 0, 1}, {1, 1, 0} };
    const auto tree = reconstruct_additive_tree(distance);
    assert(tree && tree->vertex_count == 4);
    for(auto e:tree->edges) assert(e.twice_length == 1);
}
```
