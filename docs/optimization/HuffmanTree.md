---
title: 最小費用の二分マージ木
documentation_of: ../../daily/optimization/HuffmanTree.hpp
---

非負の重み列に対して、各内部節点の重みを子の重みの和としたとき、内部節点の重み和が最小となる二分木を求める。

## API

- `huffman_tree(weights)`：入力は `vector<uint64_t>`。重み0も葉として残す。戻り値の `nodes` は重みと左右の子の番号を持つ。葉の番号は0始まりの入力順で、子を持たないときは `HuffmanTree::none`。
  内部節点は併合順に後ろへ追加するため、子の番号は親より小さい。空でない入力では節点は $2N-1$ 個。
- `root` は根の番号、`length[i]` は葉 $i$ の深さ、`cost` は各葉の重みと深さの積の総和。
- 空入力では `root=HuffmanTree::none`、節点・深さの配列は空。葉1個では `root=0`、深さと費用は0。重みが同じ候補では節点番号が小さい方を優先する。

## 使用例

重み1の葉を先にまとめる。入力順の深さは2、2、1で、重み付きの深さの和は8。

~~~cpp
#include "daily/optimization/HuffmanTree.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const auto r = huffman_tree({1,1,4});
    assert(r.length[0] == 2 && r.length[1] == 2 && r.length[2] == 1);
    assert(r.cost == 8 && r.nodes[r.root].weight == 6);
}
~~~

## 制約（適用条件）

- 内部節点の重みまたは累積費用が `uint64_t` に収まらなければ `std::overflow_error`。
- $N\geq2$ で時間 $O(N\log N)$、空間 $O(N)$。
