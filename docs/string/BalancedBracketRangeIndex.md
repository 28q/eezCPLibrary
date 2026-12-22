---
title: 区間内の正しい括弧部分文字列の個数と最長区間
documentation_of: ../../fast/string/BalancedBracketRangeIndex.hpp
---

## 問題

複数種類の開き括弧・閉じ括弧と区切り記号の列が与えられる。
各問い合わせの半開区間 $[l,r)$ に含まれる、空でない正しい括弧**部分文字列**の個数と、
その中で最長の区間を求める。途中の記号を飛ばすことはできない。

括弧の対応が一部壊れていてもよい。例えば `([])[]x{}<>` では `x` が区切りとなり、
区間全体に正しい部分文字列が 7 個ある。最長は先頭の `([])[]`。

## API

`#include "fast/string/BalancedBracketRangeIndex.hpp"`、名前空間は `eez::fast`。

- `BalancedBracketRangeIndex(text)`：`std::string_view` なら ASCII の `() [] {} <>` を認識する。
  それ以外のバイトは区切り。位置はバイト単位。
  `std::span<const int>` なら正の $t$ を開き括弧、$-t$ を対応する閉じ括弧、0 を区切りとして扱う。
  対応する開き括弧がない閉じ括弧（`INT_MIN` など）も入力できる。
- `query(l,r)`：`{count,longest}` を返す。個数は出現数で `uint64_t`。
  同じ最長長なら左端が最小の区間を返す。解がなければ `count=0, longest=nullopt`。
- `size()` は元の列の長さ。構築後は元の入力を借用しない。

空区間を許す。範囲外や逆順の区間は `out_of_range`、長さが `INT_MAX` を超える場合は `length_error`。

~~~cpp
#include "fast/string/BalancedBracketRangeIndex.hpp"
#include <cassert>

int main() {
    const eez::fast::BalancedBracketRangeIndex index("([])[]x{}<>");
    const auto all=index.query(0,index.size());
    assert(all.count==7 && all.longest->first==0 && all.longest->second==6);
    const auto tail=index.query(7,11);
    assert(tail.count==3 && tail.longest->first==7 && tail.longest->second==11);

    const int bracket[]{7,9,-9,-7,0,2,-2};
    const eez::fast::BalancedBracketRangeIndex typed(bracket);
    assert(typed.query(0,7).count==3);
}
~~~

## 仕組み

全体をスタックでマッチする。区切りや種類の合わない閉じ括弧では、未対応の開き括弧を捨てる。
局所的に正しい部分文字列を読む間は、その部分の一番外の開き括弧より前のスタックを参照しない。
したがって全体を走査しても、その部分での対応は変わらない。

対応した一組の括弧を 1 ノードにすると、正しい部分文字列は連続する兄弟の列になる。
含まれる兄弟が $k$ 個なら、それらの内部の答えに加え、兄弟自身の連結が $k(k+1)/2$ 個ある。
最長は兄弟全体をつなげた区間。トップレベルでは、未対応の記号を挟む別々の列をつながない。

問い合わせの両端が異なる枝に入る場合、共通祖先の完全に含まれる兄弟と、
左右の切られた枝を別々に集計する。切られた枝では、境界から祖先までのパス上で完全に入る
兄弟だけを集計する。境界がその位置を所有する括弧の端と一致するときだけ、
その括弧自身を含む連結を補う。

## 計算量

列長を $N$、64 要素ごとの静的 RMQ のブロック数を $B$ とする。
HLD（頂点から祖先までのパスを高々対数個の区間に分解する方法）と静的 RMQ を使う。

- 構築と領域：$O(N+B\log B)$。小さい入力でも対数項は少なくとも定数とする。
- 1 区間の照会：$O(\log N)$。構築後は照会順に制約がない。

個々の範囲が正しい括弧列であるか、または括弧 1 個の変更が必要な場合は
[DynamicParentheses](https://28q.github.io/eezCPLibrary/daily/string/DynamicParentheses.hpp.html)
が別にある（丸括弧用）。

## 実測

`benchmarks/balanced_bracket_range_index.cpp`、GCC 14、`-O3 -DNDEBUG -mno-avx -mno-avx2`。
同じ CPU に固定した 3 回の中央値（ms）。比較先は照会ごとにスタックで区間を 1 回だけ走査し、
同じ個数と最長区間を返す。構築・照会・合計は別々に中央値を取った。

| 列長・照会数・条件 | 構築 | 照会 | 合計 | スタック走査 |
| --- | ---: | ---: | ---: | ---: |
| 140,000・12,000、複数種類と区切り、広い区間 | 17.28 | 5.05 | 22.34 | 2,689 |
| 160,000・10,000、深い入れ子、広い区間 | 37.23 | 3.96 | 40.99 | 1,932 |
| 140,000・12,000、長さ 0〜8 の区間 | 13.89 | 4.27 | 18.16 | 0.73 |
| 140,000・8、広い区間 | 11.97 | 0.01 | 11.98 | 1.22 |

照会が少ないか短い区間ばかりなら、前処理のいらないスタック走査の方が速い。

検索例：括弧列、正しい部分文字列、区間個数、最長区間、balanced bracket substring queries。
