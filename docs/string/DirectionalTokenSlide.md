---
title: L の左移動・R の右移動による空欄付き文字列の最小変換回数
documentation_of: ../../daily/string/DirectionalTokenSlide.hpp
---

## 問題

文字 `L`、`R`、空欄 `_` からなる等長の一次元列 $P,Q$ が与えられる。1回の操作では、`L` は左隣の `_`、`R` は右隣の `_` とだけ交換できる。文字の飛び越しや、`L` と `R` の交換は不可。$P$ を $Q$ にできるか、可能なら最小操作回数を求める。


例えば `_L__R__R_` から `L______RR` へは、左駒を 1 マス、右端の駒を 1 マス、残りの右駒を 3 マス動かす。答えは **5 手**。

## API

- `directional_token_slide_distance(P, Q)`：最小手数を `optional<uint64_t>` で返す。手順を保存しない。
- `directional_token_slide_plan(P, Q)`：`moves`（最小手数）と `runs`（その順番で実行できる圧縮手順）を返す。各 `{from, to}` は、現在の 0-indexed 盤面で `from` にいる駒を `to` まで 1 マスずつ動かす指示。一度に飛び越す操作ではない。

どちらも入力は `string_view`。長さの不一致・規定外の文字・変換不能の場合は `nullopt`。空盤面同士や同じ有効な盤面同士は 0 手。到達できても手数が `uint64_t` に収まらなければ `overflow_error`。

~~~cpp
#include "daily/string/DirectionalTokenSlide.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p = directional_token_slide_plan("_L__R__R_", "L______RR");
    assert(p && p->moves == 5 && p->runs.size() == 3);
    assert(p->runs[0].from == 1 && p->runs[0].to == 0);
    assert(!directional_token_slide_distance("L_", "_L")); // L は右に動けない
}
~~~

## 判定と手順の根拠

駒同士は追い越せないので、左から $i$ 番目の駒は移動後も $i$ 番目である。対応する駒の種類が等しく、元の位置 $s_i$、目標の位置 $t_i$ が次を満たすことが必要になる。

- `L` なら $t_i\le s_i$。
- `R` なら $s_i\le t_i$。

これは十分でもある。まず `L` を左から順に目標位置まで動かす。前方の `L` は既に自分の目標位置におり、前方の `R` はその目標位置よりも右にはいない。どちらも今の駒の目標位置より左側にあるため、通路は空いている。次に `R` を右から順に動かせば、前方の駒はすべて自分の目標位置にいる。

各駒の進む向きは固定なので、成功するどの手順でも手数は $\sum_i \lvert s_i-t_i\rvert$。移動する各駒につき 1 区間の指示でこの手数を達成する。

## 計算量

盤面長 $N$ に対し両 API とも時間 $O(N)$。手数のみの追加領域は $O(1)$。圧縮手順は最大 $N$ 件で、構築時の領域は $O(N)$。手順全体を 1 手ずつ展開するときだけ手数に比例する時間がかかる。
