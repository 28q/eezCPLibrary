---
title: Prüfer 符号の変換
documentation_of: ../../daily/tree/PruferCode.hpp
---

頂点に 0 始まりのラベルが付いた木に対し、最小ラベルの葉を順に削除したときの隣接頂点列を求める。逆に、その列から木を復元する。

頂点番号は $0,\ldots,N-1$ で、$N\geq2$。辺に重みはなく、根も指定しない。

## API

- `encode_prufer(n,edges)`: ラベル付き木を長さ $N-2$ の整数列に変換する。残りが二頂点になるまで、最小番号の葉を削除してその隣接頂点を順に記録する。
- `decode_prufer(code)`: 長さ $N-2$ の列から辺のリストを復元する。辺の向きとリストの順序は木の同一性に影響しない。

空の符号は二頂点の木を表す。一頂点と空の木は対象外。頂点数を固定するとラベル付き木と符号は一対一に対応する。

## 計算量

変換・復元の時間は $O(N\log N)$、領域は $O(N)$。最小番号の葉は優先度付きキューで管理する。

```cpp
#include "daily/tree/PruferCode.hpp"
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e = { {0,2}, {1,2}, {2,3} };
    auto c=encode_prufer(4,e);
    return !(c==std::vector<int>{2,2} && decode_prufer(c).size()==3);
}
```
