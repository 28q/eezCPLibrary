---
title: Prüfer 符号の変換
documentation_of: ../../daily/tree/PruferCode.hpp
---

頂点に 0 始まりのラベルが付いた木に対し、最小ラベルの葉を順に削除したときの隣接頂点列を求める。逆に、その列から木を復元する。

頂点番号は $0,\ldots,N-1$ で、$N\geq2$。辺に重みはなく、根も指定しない。

## API

- `encode_prufer(n,edges)`: ラベル付き木を長さ $N-2$ の整数列に変換する。残りが二頂点になるまで、最小番号の葉を削除してその隣接頂点を順に記録する。辺数が $N-1$ でない、端点が範囲外、自己ループがある、または入力が木でない場合は `std::invalid_argument`。
- `decode_prufer(code)`：頂点数を列長 $+2$ として無向木の辺リストを復元します。
  各記号は $0$ 以上 $N$ 未満でなければ `std::out_of_range`。同じラベルが何度現れてもよい。復元後の頂点数が `INT_MAX` を超える列長は `std::length_error`。

空の符号は二頂点を結ぶ一辺を表します。一頂点と空の木に対する符号化は例外です。
無向辺の両端や辺リスト自体の順序を変えても、同じ木なら符号は変わりません。頂点数を固定するとラベル付き木と符号は一対一に対応する。頂点 $v$ の次数は、符号に現れる回数 $+1$。復号した辺は葉を除いた順に並び、最後は残る二頂点の辺。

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
