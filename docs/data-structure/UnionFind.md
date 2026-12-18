---
title: Union-Find（連結成分・サイズ・成分一覧）
documentation_of: ../../daily/data-structure/UnionFind.hpp
---

<!-- eez:problem-statement -->

## 問題

頂点 $0,\ldots,N-1$ の無向グラフに対して、辺を追加しながら、二頂点の連結性や連結成分の大きさを求めます。

## 制約（適用条件）

- 辺の削除は扱いません。頂点は初めにすべて孤立しています。
- 追加を巻き戻す場合は `RollbackUnionFind`、旧版から枝分かれさせる場合は `PersistentUnionFind` を使います。
- $0\le N\le 2^{31}-1$。頂点の範囲検査は行いません。`uint32_t` 型で渡した頂点数が上限を超える場合は `std::length_error`。

## API

| 操作 | 返すもの |
| --- | --- |
| `UnionFind(n)` | 頂点 `n` 個の構造 |
| `merge(u,v)` | 二成分を併合。新しく併合したときだけ `true` |
| `same(u,v)` / `leader(v)` | 連結判定 / 現時点の代表元 |
| `size(v)` / `component_count()` | 頂点 `v` の成分サイズ / 現在の成分数 |
| `groups()` | 全成分の頂点列。各列は頂点昇順、列同士は最小頂点の昇順 |

型名は従来どおり `::UnionFind` です。`eez::daily::UnionFind` でも名前を参照できます。
代表元は併合によって変わります。経路を短縮するため、代表元・サイズ・連結性や、成分一覧の取得は非 `const` です。

```cpp
#include "daily/data-structure/UnionFind.hpp"
#include <cassert>
int main() {
    UnionFind uf(4);
    assert(uf.merge(0, 1));
    assert(!uf.merge(1, 0));
    assert(uf.size(1) == 2 && uf.component_count() == 3);
}
```

## 計算量

- 構築・使用領域：$O(N)$。
- `leader`・`same`・`merge`・`size`：償却 $O(\alpha(N))$。
- `component_count`：$O(1)$。`groups`：償却 $O(N\alpha(N))$、出力 $O(N)$。
