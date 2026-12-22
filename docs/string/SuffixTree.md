---
title: 圧縮接尾辞木の辺と接尾辞範囲
documentation_of: ../../daily/string/SuffixTree.hpp
---

## 問題

固定列に対して、空接尾辞まで含む圧縮接尾辞木を構成し、各節点の親・辺ラベル・部分木の辞書順範囲を求める。 終端ではない一本道を1本の辺に圧縮する。

## API

- `eez::daily::SuffixTree(s)`：`std::string_view` または整数列の `std::span` を渡す。バイトは符号なし順、整数は元の値の順に比較する。根は節点0で空接尾辞の終端。辞書順では空が先頭で、一方が他方の接頭辞なら短い方が先。
- `nodes()`：節点配列。 `parent`（根は $-1$）、`depth`（根からのラベル総長）、辞書順の `children`、`suffix_start`（非終端なら $-1$）を持つ。ある接尾辞がより長い接尾辞の接頭辞なら、内部節点も終端になる。
- `edge(v)`：親からのラベルを元の列の半開区間で返す。根の辺は $[0,0)$。ラベルの実体は保持していないので、必要なら元の列を保持する。節点番号が範囲外なら `out_of_range`。
- `suffix_node(i)`：$0\le i\le N$ の接尾辞の終端節点。`suffix_node(N)==0`。範囲外は `out_of_range`。
- `suffix_array()`：空接尾辞込みの順位順の開始位置列。長さ $N+1$ で先頭要素は $N$。
- `[rank_begin,rank_end)`：節点以下の接尾辞の順位範囲。節点そのものが終端ならそれも含まれる。

~~~cpp
#include "daily/string/SuffixTree.hpp"
#include <cassert>
int main() {
    const eez::daily::SuffixTree tree("aaa");
    const int v = tree.suffix_node(2); // "a"
    assert(tree.nodes()[v].rank_begin == 1 && tree.nodes()[v].rank_end == 4);
    assert(tree.nodes()[v].children.size() == 1);
}
~~~

## 計算量

$$N>\lfloor\mathrm{INT\_MAX}/2\rfloor-1$$ の入力には `length_error`。
$N\ge2$ で構築時間 $O(N\log N)$、構築後の保持領域 $O(N)$。構築中は一時的な `SuffixIndex` の領域が別途必要で、LCPの64要素ブロック数を $B$ としてピークは $O(N+B\log(B+1))$。$N\le1$ は定数。
辺・節点・順位範囲の取得は各 $O(1)$。配列の参照は木が保持するデータを指す。
