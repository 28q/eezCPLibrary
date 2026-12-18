---
title: 2-SAT の充足判定と割り当ての復元
documentation_of: ../../daily/logic/TwoSat.hpp
---

## API

- `TwoSat(n)` は $n$ 変数。`TwoSat::literal(i, true)` は正、`literal(i, false)` は負。否定は `a ^ 1`。
- `either(a,b)` は論理和、`implies(a,b)` は含意、`force(a)` は単位節、`exclusive_or(a,b)` はちょうど一方を真にする。
- `solve()` は `optional<vector<bool>>`。充足不能は `nullopt`。解の取得後も制約を追加して再度解ける（毎回全体を計算）。

## 計算量

各制約追加は償却 $\mathrm{O}(1)$、解く時間・領域 $\mathrm{O}(N+M)$。

変数数を $N$、追加した制約数を $M$ とする。各制約を定数本の含意辺に変換し、強連結成分順で値を決定する。固定式に対する多数の仮定照会には `TwoSatAssumptions` を使う。

```cpp
#include "daily/logic/TwoSat.hpp"
#include <cassert>
using namespace eez::daily;
int main() {
    TwoSat t(2); int a = t.literal(0), b = t.literal(1);
    t.force(a); t.exclusive_or(a,b);
    auto model = t.solve(); assert(model && (*model)[0] && !(*model)[1]);
}
```
