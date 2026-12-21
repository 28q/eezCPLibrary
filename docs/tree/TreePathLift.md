---
title: 静的な森の祖先・経路集約ダブリング
documentation_of: ../../daily/tree/TreePathLift.hpp
---

各辺の向きごとに値を持つ無向森に対し、祖先やパス上の頂点を求め、始点から終点への順序で辺値を結合する。

頂点は 0 始まり。入力は無向森。辺の自己ループや多重辺は閉路として拒否する。
値の型 `T` はコピー構築・コピー代入可能で、`op` は結合的、`one` はその両側単位元。交換則は不要です。
照会が `const` なので、`op` も `const` で呼び出せる必要があります。

## API

- `TreePathLift<T,Op>(n,edges,one,op,preferred_roots={})`: `Edge{a,b,a_to_b,b_to_a}` の列を渡す。
  各成分で優先根のうち最初のものを根とし、指定がなければ最小番号を根とする。優先根の重複指定は可だが、無視される位置でもその頂点番号は検査する。空の森は辺・優先根とも空で構築できる。
- `depth(v)`、`root(v)`: 根からの深さ、根の番号。
- `ancestor(v,k)`、`lca(a,b)`、`kth_on_path(a,b,k)`: $k$ 辺上の祖先、最小共通祖先、パスの始点から $k$ 辺後の頂点。答えがなければ `-1`。
- `fold_up(v,k)`、`fold(a,b)`: 昇り $k$ 辺、または $a\to b$ の順に結合した値。該当経路がなければ `nullopt`。$a=b$ や $k=0$ の空のパスは単位元です。

負の $k$ は `std::invalid_argument`、範囲外の頂点は `std::out_of_range`。別の木の LCA・`kth_on_path` は $-1$、別の木への `fold` は値なし。これらは成分の検査だけで定数時間。

## 計算量

頂点数 $N$、優先根リストの入力件数（重複込み）を $P$ とすると、構築 $O(N\log N+P)$、領域 $O(N\log N)$。$N\le1$ では優先根の検査以外は定数。
有効な頂点を持つ場合、各祖先・パス操作は $O(\log N)$。`depth` と `root` は $O(1)$。
値と結合のコストを定数時間とした計算量。値が変化する場合は HLD と区間データ構造を使う。

```cpp
#include <string>
#include "daily/tree/TreePathLift.hpp"
int main() {
    auto op=[](const std::string& a,const std::string& b){ return a+b; };
    using L=eez::daily::TreePathLift<std::string,decltype(op)>;
    std::vector<L::Edge> e = { {0,1,"a","A"}, {0,2,"b","B"} };
    L f(3,e,"",op);
    return !(f.fold(1,2)=="Ab" && f.kth_on_path(1,2,1)==0);
}
```
