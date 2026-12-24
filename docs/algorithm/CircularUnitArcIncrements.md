---
title: 円環上の任意の連続弧に 1 を加える
documentation_of: ../../daily/algorithm/CircularUnitArcIncrements.hpp
---

円形の整数列 P に、一周を越えない連続弧への 1 加算を繰り返し、指定した列 Q にする。 最小回数と反復数付きの円弧。

## API

`eez::daily::circular_unit_arc_increments(p,q)`

各弧は (start,length,times)。長さ N は全周。長さ違い・負の不足量は `std::nullopt`。 N が INT_MAX を超えると `std::length_error`。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/CircularUnitArcIncrements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(4), q{2,1,2,1};
    auto a=circular_unit_arc_increments(p,q);
    assert(a && a->moves==2);
}
~~~

## 成立する理由

不足量の最大値を $H$、円環の隣接差の正の部分の総和を $S$ とする。一手が覆う各点は一回、弧の開始も高々一つなので $M=\max(H,S)$ が下界。最初に $M-S$ 回全周を加える（最大と最小の差は $S$ 以下なので可能）。残りの高さは常に $0$ 以上 $S$ 以下。増加境界で弧を開き、減少境界で古い弧から閉じる。列の切れ目には末尾の残高ぶんの弧をすでに開いた状態で置き、境界の使用量を一周させる。この FIFO の開始・終了を本数単位でまとめると、各弧は一周以内で計 $S$ 本、全体で $M$ 手になる。
