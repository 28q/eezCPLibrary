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
記号数 $N$ が4096以上なら、構築時間は $O(N\log N)$、領域は $O(N)$。4096未満では定数倍が小さい従来の配列処理を使い、その経路の構築時間は $O(N^2)$。1語に必要なビット数を $L$ とすると、符号化・復号は $O(L)$。空の符号語は定数時間。

大きい入力では、結合候補の判定に必要な部分列の両端の重み・最大重みをスプレー木に保持する。移動する位置は従来と同じく、結合後の重み以上である最後の項目の直後。同点での結合順も変わらないため、葉の深さ・符号語・各ノードの番号は従来と同じになる。

参考：[Garsia–Wachs の原論文](https://doi.org/10.1137/0206045)。

## 実測

`benchmarks/alphabetic_prefix_tree.cpp` で従来の配列版と全ノード・親子関係・深さ・費用を照合した。GCC 14 `-O3 -mno-avx -mno-avx2`、固定シード、全構築を含む交互実行の中央値。

| 記号数・重み | 従来の配列版 | 現在の自動選択 |
| --- | ---: | ---: |
| 64・乱数 | 0.0022 ms | 0.0022 ms（配列） |
| 4,095・乱数 | 5.31 ms | 5.50 ms（配列） |
| 4,096・乱数 | 5.58 ms | 2.15 ms（スプレー木） |
| 4,096・すべて0 | 2.36 ms | 0.54 ms（スプレー木） |
| 32,000・乱数 | 516 ms | 23.7 ms（スプレー木） |

少数の記号ではスプレー木を組む費用が見合わないため、従来版を残している。公式の Slimes の制約内では従来版を使う。

## 検証問題

- [AtCoder Educational DP Contest N: Slimes](https://atcoder.jp/contests/dp/tasks/dp_n)（隣り合う区間の合体費用）
