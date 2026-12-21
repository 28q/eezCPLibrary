---
title: 仮定付き 2-SAT の一括判定
documentation_of: ../../daily/logic/twosat_assumptions.hpp
---

固定した 2-CNF に対し、問い合わせごとに「このリテラルを全て真にする」
という仮定を追加できるか調べる。各問い合わせは独立。

## API

- `TwoSatAssumptions s(n, clauses)`：変数は 0 始まり。
  各節はリテラルの組 `(a,b)` で `a OR b` を表す。
  単位節は `(a,a)`。節の型は `std::vector<std::pair<int,int>>`。
- `TwoSatAssumptions::literal(v, positive)`：正なら `2*v+1`、負なら `2*v`。
  否定は最下位ビットを反転する。リテラル番号は `[0,2*n)`。
- `s.consistent()`：仮定なしで充足可能か。
- `s.satisfiable(assumptions)`：各 `std::vector<int>` に書いた全リテラルを
  真にできるかを、問い合わせ順の `std::vector<bool>` で返す。
  仮定の空列・重複を許す。解の代入自体は返さない。

範囲外のリテラルは `std::out_of_range`。変数数が負または
`INT_MAX / 2` を超える場合は `std::invalid_argument`。

```cpp
#include "daily/logic/twosat_assumptions.hpp"

int main() {
    using S = eez::daily::TwoSatAssumptions;
    const int x = S::literal(0, true), y = S::literal(1, true);
    const std::vector<std::pair<int, int>> clauses{ {x ^ 1, y} };
    const S s(2, clauses); // x => y
    const std::vector<std::vector<int>> asks{ {x}, {x, y ^ 1}, {} };
    return s.satisfiable(asks) == std::vector<bool>{true, false, true} ? 0 : 1;
}
```

### 原理と計算量

含意グラフを強連結成分に縮約する。基礎式が充足可能なら、仮定から
到達するリテラル群が変数とその否定を同時に含むときに限り
仮定を満たせない。64 問ずつワードに載せ、縮約 DAG を伝播する。

変数数 $n$、節数 $m$、問い合わせ数 $q$、仮定の総リテラル数 $A$。
構築は $O(n+m)$ 時間・空間。バッチ判定は $n>0$ なら $O(A+q(n+m))$ 時間。
変数なしなら $O(q)$ 時間。入力以外の空間は $O(n+m+q)$。
