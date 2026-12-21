---
title: 辺を追加した履歴の連結成分を調べる (UnionHistory)
documentation_of: ../../daily/data-structure/UnionHistory.hpp
---

無向辺を追加する順序が分かっているときに、
各時点の連結成分や成分サイズ、2 頂点が初めてつながった時点を調べます。
問い合わせは任意の順序で出せます。例えば、時系列の辺の一覧から
指定日に頂点が属していた成分の大きさを求められます。

```cpp
#include "daily/data-structure/UnionHistory.hpp"

int main() {
    std::vector<std::pair<int, int>> edges;
    edges.emplace_back(0, 1);
    edges.emplace_back(0, 1); // 重複でも時点を 1 つ進める
    edges.emplace_back(1, 2);
    eez::daily::UnionHistory d(4, edges);
    if (d.component_size(0, 2) != 2 || d.first_connected(0, 2) != 3) return 1;
    return d.first_connected(0, 3).has_value();
}
```

## API

型名は `eez::daily::UnionHistory` です。頂点 ID は 0 始まりです。

- `UnionHistory(int n, std::span<const std::pair<int, int>> attempts)`:
  n 頂点と、入力順に辺を追加した履歴を渡します。自己ループや多重辺を許します。
- `int component(int v, int prefix) const`:
  先頭 prefix 本の辺を追加した時点で v を含む連結成分の ID。
  ID は同じ時点での成分比較に使い、元の頂点番号や代表頂点とはみなしません。
- `int component_size(int v, int prefix) const`:
  同じ時点での成分の頂点数。
- `std::optional<int> first_connected(int u, int v) const`:
  u, v が初めて同じ成分になった prefix。最後までつながらなければ `std::nullopt`。

prefix = 0 は辺がない状態です。重複や既に頂点同士がつながっている場合も、
辺を 1 本入力するたびに prefix が 1 増えます。
同じ頂点同士の `first_connected` は 0 です。
頂点 ID の範囲は $[0,N)$、prefix は $[0,M]$。不正な値は `std::out_of_range`。
頂点数が $0$ なら空の履歴だけが有効で、頂点照会はできません。
負の頂点数は `std::invalid_argument`。頂点数が `INT_MAX / 2` を超えるか、入力の辺数が `INT_MAX` を超える場合は `std::length_error`。
構築後の辺の追加・削除や履歴の分岐には対応していません。

## 仕組みと計算量

Union-Find で異なる成分を併合するたびに、両成分を子とする親を作り、
併合した時点と成分サイズを記録します。
頂点から見て希望時点までに作られた最も高い祖先が、その時点の成分です。
最後の状態で連結な 2 頂点について、最小共通祖先の作成時点が初めてつながった prefix になる。
どちらも祖先をダブリングして探します。

頂点数を $N$、辺追加の入力回数を $M$ とする。$N\ge2$ で構築は $O(M\alpha(N)+N\log N)$、領域は $O(N\log N)$。
有効な頂点照会は $O(\log N)$。$N=1$ では各追加試行・照会、初期化・領域が定数。C++20 で動作し、AVX2 は不要です。
