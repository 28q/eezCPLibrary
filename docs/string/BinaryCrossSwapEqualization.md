---
title: 2 本の二進列を列間交換で一致させる最小回数
documentation_of: ../../daily/string/BinaryCrossSwapEqualization.hpp
---

## 問題

2 種類の文字からなる等長の文字列 $P,Q$ が与えられる。1 手で **$P$ の 1 文字と $Q$ の 1 文字を交換**する。2 本を同じ文字列にできるかを判定し、できるなら最小手数と交換手順を求める。添字が等しい位置どうしも交換できる。$Q$ は固定された目標ではなく、両方の列が変化する。

例えば `01` と `10` では、まず $P_0$ と $Q_0$ を交換して `11` と `00` にする。次に $P_0$ と $Q_1$ を交換すれば、どちらも `01` となる。この 2 手が最短。

## API

- `binary_cross_swap_equalization_count(P, Q, a='0', b='1')`：`optional<size_t>` で最小手数を返す。
- `binary_cross_swap_equalization_plan(P, Q, a='0', b='1')`：最短手順を実行順の `vector<pair<size_t,size_t>>` で返す。各 $(i,j)$ は 0 始まりで、現在の $P_i$ と $Q_j$ を交換する。

どちらも文字列は `string_view`。文字種は異なる 2 個のバイト値を指定する。入力長の不一致・不正な文字種・範囲外の文字・変換不能は `nullopt`。同じ有効な文字列どうしは、空列も含め 0 手。

~~~cpp
#include "daily/string/BinaryCrossSwapEqualization.hpp"
#include <cassert>
#include <string>
#include <utility>
int main() {
    std::string p = "xy", q = "yx";
    const auto w = eez::daily::binary_cross_swap_equalization_plan(p, q, 'x', 'y');
    assert(w && w->size() == 2);
    for (auto [i,j] : *w) std::swap(p[i], q[j]);
    assert(p == q);
}
~~~

## 判定と最小性

同じ添字で上下の文字が異なる位置を、上が $a$・下が $b$ の型（個数 $u$）と、その逆（個数 $v$）に分ける。$u+v$ が奇数なら、二列全体に含まれる文字 $a$ の個数も奇数となる。一致した二列では各文字の総数は偶数なので不可能。

- 同じ型の 2 箇所は、片方の上ともう片方の下を交換すると 1 手で両方直る。各手で直せるのは高々 2 箇所なので、$u,v$ がともに偶数なら $(u+v)/2$ 手が最短。
- $u,v$ がともに奇数の場合、この方法では異なる型が一つずつ残る。まず一方の同じ添字どうしを交換して型を揃え、次の 1 手で両方直す。合計は $(u+v)/2+1$ 手。これより少ないためには全手で 2 箇所ずつ直す必要があるが、それが可能なのは同じ型どうしだけで、各型の奇数性が残るため不可能。

## 計算量・検証

列長 $N$ に対し、両 API の時間は $O(N)$。手数のみなら追加領域 $O(1)$、手順の構成でも出力以外には $O(1)$ 領域しか使わない。不能な入力で手順を余分に保存しないよう、先に手数を確定してから出力を構築する。

[LeetCode 1247: Minimum Swaps to Make Strings Equal](https://leetcode.com/problems/minimum-swaps-to-make-strings-equal/) は文字を `x,y` に固定した場合。公開例に加え、長さ 7 以下の全二進列対を、列間交換を直接列挙する BFS の最短距離と照合し、返した手順を再生する。
