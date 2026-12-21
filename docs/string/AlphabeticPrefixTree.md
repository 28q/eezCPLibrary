---
title: 記号順を保つ最小費用の二進接頭辞木
documentation_of: ../../daily/string/AlphabeticPrefixTree.hpp
---

## 問題

記号順に並んだ非負重みに対して、符号語の辞書順が記号順と一致する二進接頭辞符号を作る。
重みと符号長の積の総和を最小にする。

## API

- `eez::daily::AlphabeticPrefixTree(weights)`：`span<const uint64_t>` の重みを渡す。重み0も葉として残す。最適費用が符号なし64ビットを超えると `std::overflow_error`。木のノード数が配列の上限を超える場合は `std::length_error`。
- `cost()` は最小費用、`depths()` は各記号の符号長。`nodes()` の最初の $N$ 個が入力順の葉。各ノードは `left,right,parent`、存在しない番号は `npos`。葉・記号・ノードはいずれも0始まり。
- `root()` は根の番号。空列では `root()==npos`、費用は0で、空ビット列も復号できない。1記号では根が葉で、空の符号語だけが記号0に復号される。
- `code(i)`：記号 $i$ の0/1列。番号不正なら `out_of_range`。`decode_code(bits)`：ちょうど1語を復号し、途中・余剰・不正なビットを含むと `nullopt`。ビットは1バイトずつ指定する。

~~~cpp
#include "daily/string/AlphabeticPrefixTree.hpp"
#include <cassert>
int main() {
    const std::uint64_t weights[]{10,20,30,40};
    const eez::daily::AlphabeticPrefixTree tree(weights);
    assert(tree.cost()==190 && tree.decode_code(tree.code(2))==2);
}
~~~

## 計算量

Garsia–Wachs 法の結合段階で最適な葉の深さを求め、元の記号順でその深さを実現する木に組み直す。
記号数 $N$ に対して構築時間 $O(N^2)$、領域 $O(N)$。1語に必要なビット数を $L$ とすると、符号化・復号は $O(L)$。その件数が $0$ の場合は定数時間。

参考：[Garsia–Wachs の原論文](https://doi.org/10.1137/0206045)。

## 検証問題

- [AtCoder Educational DP Contest N: Slimes](https://atcoder.jp/contests/dp/tasks/dp_n)（隣り合う区間の合体費用）
