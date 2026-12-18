---
title: オートマトンが受理する語への最小編集
documentation_of: ../../daily/string/EditDistanceToAutomaton.hpp
---

## 問題

入力バイト列と決定性有限オートマトンに対して、挿入・削除・置換を各1回とし、受理されるいずれかの語への最小編集回数を求める。受理語と編集手順も復元する。

## API

- `eez::daily::EditDistanceToAutomaton(alphabet,transition,start,accepting)`：遷移表の列は重複のない `alphabet` の順。 行は状態、列はバイト。 `-1` は遷移なし。受理状態は0始まりIDの列で渡す。
  初期・受理・遷移先の状態番号が不正な場合、いずれかの行の長さが文字集合の長さと異なる、または文字集合の重複は `std::invalid_argument`。
- `query(text,traceback=true)`：述語ではなく最小 `cost` を返す。受理語がない場合は `nullopt`。復元を有効にすると `accepted` と `edits` を持つ。
- 操作は `keep`、`replace`、`erase`、`insert`。 `erase` の `byte` は消すバイト、それ以外は出力するバイト。復元を無効にすると両方の出力列は空。同じ最小費用の受理語や手順の中で、辞書順最小は保証しない。
  本文に文字集合外のバイトがあってもよい。削除するか、許された遷移のバイトへ置換する。

~~~cpp
#include "daily/string/EditDistanceToAutomaton.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::size_t accepting[]{0};
    const eez::daily::EditDistanceToAutomaton index("ab", { {1, -1}, {-1, 0} }, 0, accepting);
    const auto r = index.query("aa");
    assert(r && r->cost == 1 && r->accepted == "ab");
}
~~~

## 計算量

入力長 $N$、状態数 $S$、文字数 $A$ として、受理状態列の長さを $F$ として構築時間 $O(S(A+1)+F)$。1照会は時間 $O((N+1)S(A+1))$、空間 $O((N+1)S)$。
入力位置と状態の直積で、編集コスト0・1の辺を最短路探索する。
