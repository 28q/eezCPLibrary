---
title: 二進列を接頭辞の逆順化と 0・1 反転で変換
documentation_of: ../../daily/string/BinaryPrefixReverseComplement.hpp
---

## 問題

等長の二進文字列 $P,Q$ に対し、$P$ を $Q$ に変える手順を一つ求める。
1 回の操作は、先頭 $k$ 文字を**逆順にし、さらにその全ビットを反転する**こと。例えば `00101` の先頭 3 文字に適用すると `01101` になる。逆順化だけ・ビット反転だけを選ぶことはできない。

## API

`binary_prefix_reverse_complement_plan(P, Q)` は、実行順に並んだ接頭辞の長さを `optional<vector<size_t>>` として返す。各要素 $k$ の範囲は $1\le k\le N$。等長の二進列は必ず変換できる。長さの不一致または `0`, `1` 以外の文字があれば `nullopt`。

戻り値の長さは実際に使う手数であり、**最小手数ではない**。例えば `001` から `000` へのこの手順は 4 手だが、接頭辞長 2, 3 を順に使えば 2 手で済む。

~~~cpp
#include "daily/string/BinaryPrefixReverseComplement.hpp"
#include <cassert>
#include <cstddef>
#include <vector>
int main() {
    const auto plan = eez::daily::binary_prefix_reverse_complement_plan("00001", "11101");
    assert(plan && *plan == std::vector<std::size_t>{3});
}
~~~

## 構成と計算量

末尾から順に 1 文字ずつ固定する。未確定の長さを $k$ とする。

1. 末尾が目標と一致すれば、何もしないでその位置を確定する。
2. 不一致なら、先頭のビットを調べる。目標の末尾と同じなら、まず長さ 1 の操作で反転する。
3. 長さ $k$ の操作を行うと、先頭のビットが反転して末尾に移り、目標と一致する。確定済みの接尾辞には触れない。

未確定部分は元の文字列の連続区間で、元の向きのままか、逆順かつ反転済みかのどちらかである。長さ 1 の事前操作で変えたビットは直後に確定されるため、残りの区間には影響しない。この性質で区間の両端と向きだけを管理し、毎回の書き換えを省く。

$N>0$ のとき、最後の 1 ビットには高々 1 手なので全体で高々 $2N-1$ 手。$N=0$ なら空の手順を返す。時間 $O(N)$、返す手順を除く追加領域 $O(1)$。
