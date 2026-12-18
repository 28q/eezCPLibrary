---
title: 重心分解（重心木・重心祖先までの距離）
documentation_of: ../../daily/tree/CentroidDecomposition.hpp
---

無向森に対し、各連結成分を重心で再帰的に分割した重心木を求める。
距離を保存する場合は、各頂点とその重心祖先との**元の森における距離**も求める。

## API

`CentroidDecomposition(n, edges, store_distances=false)`: 0 始まりの頂点番号の対を渡す。重心の判定基準は頂点数。
重心が二つある部分木では、どちらを選ぶかは規定しません。
空の森や孤立頂点を許し、自己ループ・平行辺を含む森でない入力には `std::invalid_argument`。範囲外の端点は `std::out_of_range`。

- `parent[v]`: 重心木の親。各成分の根では $-1$。
- `level[v]`: 成分の根を深さ 0 とする重心木の深さ。
- `dist[v][i]`: 深さ $i$ の重心祖先までの元の森での辺数。$0\le i\le \mathtt{level}[v]$。保存を指定しない場合は `dist` 自体が空。

```cpp
#include "daily/tree/CentroidDecomposition.hpp"
int main() {
    std::vector<std::pair<int, int>> e = { {0, 1}, {1, 2}, {1, 3} };
    eez::daily::CentroidDecomposition c(4, e, true);
    // 頂点 0 の重心祖先をたどり、元の木で 1 辺離れた重心を得る。
    for (int a = 0; a != -1; a = c.parent[a])
        if (c.dist[0][c.level[a]] == 1) return a != 1;
    return 1;
}
```

## 計算量

重心を取り除くと、残る各成分の頂点数は元の半分以下になる。
構築は $O(N\log N)$、親をたどる列挙は $O(\log N)$（$N\le1$ では定数時間）。
距離表を除いた作業領域は $O(N)$。距離表は各頂点につき重心木の深さに $1$ を足した要素数で、最悪 $O(N\log N)$（$N\leq 1$ では定数領域）。深い森でも再帰スタックは使いません。
