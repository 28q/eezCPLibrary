---
title: 圧縮接尾辞木の辺と接尾辞範囲
documentation_of: ../../daily/string/SuffixTree.hpp
---

## 問題

固定列の全接尾辞を格納するトライを、非終端の一本道をまとめて圧縮する。
木を構成し、各節点に対して親・辺ラベル・終端の接尾辞・部分木に含まれる接尾辞の辞書順範囲を求める。

## API

- `eez::daily::SuffixTree(s)`：バイト列、または整数列の `span` を渡す。根は節点 $0$。空接尾辞も含め、短い接頭辞を先に並べる。
- `nodes()`：節点配列。 `parent`、`depth`（根からのラベル総長）、辞書順の `children`、`suffix_start`（非終端なら $-1$）を持つ。
- `edge(v)`：親からのラベルを元の列の半開区間で返す。根の辺は空。ラベルの実体を使う場合は元の列を保持する。
- `suffix_node(i)`：開始位置 $i$ の接尾辞を表す節点。 `suffix_array()`：空接尾辞込みの順位順の開始位置配列。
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

長さ $N$ に対し構築時間 $O(N\log N+N)$、構築後の格納空間 $O(N+1)$。辺・節点・順位範囲の参照は各 $O(1)$。
