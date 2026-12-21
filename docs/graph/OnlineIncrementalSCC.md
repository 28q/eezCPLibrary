---
title: 辺追加に対応するオンライン強連結成分 (OnlineIncrementalSCC)
documentation_of: ../../daily/graph/OnlineIncrementalSCC.hpp
---

辺がない有向グラフから始めて、辺を一本ずつ追加する。追加後の強連結成分の個数、各頂点の所属や、成分同士を結ぶ縮約グラフを求める。

## 問題例

依存関係が一件ずつ追加される。互いに到達可能になった項目は一グループにまとめ、現在のグループの一覧と、その間の依存関係を確認する。

## API

- `OnlineIncrementalSCC(n)`: 頂点数を指定して辺のないグラフを作る。`insert(u,v)` は有向辺を追加し、併合された旧成分の個数（併合がなければ 0）を返す。
- `representative(v)` は元頂点番号で表した代表。併合により変わりうる。`same(u,v)`、`component_count()`、`component_size(v)` は定数時間。
- `members(v)` は成分内の頂点の参照。次の辺追加で変わりうる。`component_order()` は代表のトポロジカル順、`condensation_edges()` は代表間の重複を除いた辺。
- 初めから全ての辺追加列が分かり、併合時点だけが欲しい場合は `incremental_scc_events` を検討する。辺削除は未対応。

## 計算量

前向き追加 $O(1)$、逆向き・併合なし $O(E_A+A\log A)$、併合 $O(N+M)$、領域 $O(N+M)$。到達頂点数が $1$ 以下のときは $O(E_A)$ に定数時間を加える。
$N$ は元頂点数、$M$ は現在保持する成分間辺数（重複込み）、$A$ は探索頂点数、$E_A$ は走査辺数。前向き追加は配列拡張について償却。縮約グラフ出力は $O(N+M)$。 C++20、AVX2 不要です。

強連結成分のトポロジカル順を保持する。逆向きの辺を追加したときだけ探索し、閉路ができれば終点から到達でき、かつ始点に到達できる成分を全て縮約する。

```cpp
#include "daily/graph/OnlineIncrementalSCC.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        OnlineIncrementalSCC s(3);
        assert(s.insert(1,2)==0 && s.insert(2,0)==0);
        assert(s.insert(0,1)==3 && s.component_count()==1);
        assert(s.same(0,2) && s.component_size(1)==3);
}
```
