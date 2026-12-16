---
title: 複数の木上パスに覆われる頂点・辺の順位
documentation_of: ../../daily/tree/TreePathCoverageIndex.hpp
---

# 複数の木上パスに覆われる頂点・辺の順位

いくつかのパスに利用回数があるとき、合計利用回数がしきい値以上の頂点や辺を集め、
ラベルの範囲別件数や第 k 小を求めます。条件を満たした頂点・辺は一度だけ数えます。

## API

- `TreePathCoverageIndex(parent,labels,mode=Mode::vertex)`：固定された根付き森。
  `parent[v]=-1` は成分の根です。`Mode::edge` では v のラベルが
  親と v を結ぶ辺に対応し、根のラベルは使いません。ラベルは符号付き64ビットです。
- `prepare(paths,threshold=1)`：`Path{u,v,multiplicity}` の列と正のしきい値。
  利用回数は符号なし64ビットで、既定は1、0は集計しません。
  端点は常に同じ成分内でなければなりません。自己パスは頂点モードだけに寄与します。
- 結果の `size()` は対象数、`count_below(x)` は x 未満、
  `count_range(lo,hi)` は半開区間のラベル数、
  `kth(k)` は0始まりの第 k 小です（範囲外なら `nullopt`）。
  準備済み結果は元のインデックスを破棄しても使えます。

根から各頂点までのラベルの度数表を永続化します。
問い合わせではパスの端点と LCA で差分を取り、仮想森上で集約します。
k 本のパスの準備は O(k log(k+1)+k log(n+1))、追加領域は O(k)。
準備後の検索は異なるラベル数 σ に対し O(k log(σ+1)) です。
前処理・保持領域はそれぞれ O(n log(σ+1)+n log n)、O(n log(σ+1)+n)。

```cpp
#include <cassert>
#include "daily/tree/TreePathCoverageIndex.hpp"
int main(){
    using I=eez::daily::TreePathCoverageIndex;
    const int parent[] = {-1,0,1};
    const std::int64_t label[] = {9,3,5};
    const I index(parent,label);
    const I::Path paths[] = { {0,2,1}, {1,2,1} };
    auto result=index.prepare(paths,2);
    assert(result.size()==2 && result.kth(0)==3);
}
```

[SPOJ COT](https://www.spoj.com/problems/COT/) の単一パス第 k 小は特殊例です。
