---
title: 連結文法で圧縮された列のパターン出現数
documentation_of: ../../daily/string/GrammarPatternOccurrences.hpp
---

## 問題

固定パターンに対して、リテラル・連結・反復の組合せで表した長いバイト列に含まれる出現を、圧縮を解かずに数える。
連結の境界をまたぐ出現や、位置の重なった出現も数える。

## API

- `eez::daily::GrammarPatternOccurrences(p)`：照合器を作る。 `literal(s)`、`concat(left,right)`、`repeat(node,copies)`：登録済みの列を使って次の列を作り、IDを返す。 `copies` は64ビット符号なしで、0回なら空列を登録する。ID は 0-indexed で登録順、未登録 ID を参照すると `std::out_of_range`。
- `occurrences(node)`：列全体の出現回数。空パターンの場合は、先頭を含めた全境界を数える。
- `apply(node,state)`：KMP状態から列を読んだ後の状態と、読み取り中に終わった出現の個数を `StateResult{state,matches}` で返す。状態は $0\le\texttt{state}<\texttt{states()}$、範囲外は `std::out_of_range`。空パターンでは開始時点の境界を含めない。
- 回数が `UINT64_MAX` を厳密に超えた場合にだけ `overflow` が真となり、`value` は飽和する。展開長自体に64ビット上限はない。非空パターンの出現数は展開長とは独立に飽和するので、巨大な展開長でも出現数が小さければ `overflow=false`。

~~~cpp
#include "daily/string/GrammarPatternOccurrences.hpp"
#include <cassert>
int main() {
    eez::daily::GrammarPatternOccurrences index("aba");
    const auto root = index.repeat(index.literal("ab"), 1000000000);
    assert(index.occurrences(root).value == 999999999);
}
~~~

## 計算量

$M=\max(1,|P|)$ とする。初期構築は時間・空間 $O(256M)$。
長さ $L$ のリテラルは $O(M(L+1))$、連結は $O(M)$、回数 $C$ の反復は $O(M(1+\log(C+1)))$。
各登録列は $O(M)$ 領域、出現数と状態の照会は $O(1)$。
