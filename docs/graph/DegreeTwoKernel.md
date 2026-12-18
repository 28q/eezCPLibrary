---
title: 無向グラフの次数 2 の鎖圧縮 (DegreeTwoKernel)
documentation_of: ../../daily/graph/DegreeTwoKernel.hpp
---

無向グラフと、残すことが指定された頂点が与えられる。残す指定のない次数 2 の頂点を通る最大の鎖を一本の辺に縮め、元の頂点・辺への対応を求める。

## 問題例

分岐点と一部の観測点だけを残して道路網を小さくする。圧縮辺について、元の道路をたどる順序や観測点の間にあった頂点を取り出せる。

## API

- `degree_two_kernel(n,edges,protected_vertices={})`: 無向多重グラフを圧縮する。自己ループは次数に 2 を加える。保護された頂点、次数 2 でない頂点は必ず残す。保護頂点の重複指定は可。負の頂点数は `std::invalid_argument`、辺端点・保護頂点が範囲外なら `std::out_of_range`。
- `kernel_to_original` と `original_to_kernel` は頂点番号の対応。圧縮された頂点は後者では -1、`suppressed_vertex` の `{chain,offset}` で鎖番号と `chains[chain].vertices` における $0$ 始まりの位置が得られる。残った頂点の `suppressed_vertex` は `nullopt`。
- `chains` は圧縮辺。`from,to` は圧縮後の頂点番号、`vertices,edges` は走査順の元頂点・辺 ID。`edge_location` は各元辺の鎖番号と `chains[chain].edges` 内の $0$ 始まりの位置。元辺は必ずどれかの鎖に一度だけ現れ、閉じた鎖では両端の元頂点が同じ。
- 全頂点が保護されていない次数 2 の連結成分では、最小番号の頂点を残して圧縮辺を一つの自己ループにする。重みの合成は利用側で行う。

## 計算量

時間 $O(N+M+P)$、領域 $O(N+M)$。
$N$ は頂点数、$M$ は辺数、$P$ は保護指定の個数。 C++20、AVX2 不要です。

残す頂点から未使用の辺を出発し、次の残す頂点まで次数 2 の鎖をたどる。残す頂点を含まない連結成分は閉路なので、代表頂点を一つ残す。

```cpp
#include "daily/graph/DegreeTwoKernel.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2}, {2,3} };
        const auto k = degree_two_kernel(4,edges);
        assert(k.chains.size() == 1 && k.chains[0].edges.size() == 3);
        assert(k.suppressed_vertex[2]->offset == 2);
}
```
