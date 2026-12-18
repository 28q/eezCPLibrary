---
title: 階段型 Monge 下側包絡
documentation_of: ../../daily/dp/staircase_monge_envelope.hpp
---

<!-- eez:problem-statement -->

## 問題

### 与えられるもの

- 列 0,...,C−1 とコスト関数 C(i,x) があり、行 i が開始列 first[i] とともに順に追加されます。

### 求めるもの

- 照会列 x で有効な行の最小値と行番号を返します。同値なら最も後に追加した行、有効な行がなければ空です。

## 制約（適用条件）

- 各行の有効区間は [first[i], C)。開始列は非減少です。
- 新しい行が古い行以下になると、以後の共通有効列でもその順序を保つ必要があります。Monge は十分条件です。

## API

- `StaircaseMongeEnvelope env(columns, cost)`：列は 0 始まりで `[0, columns)`。
  `cost(row, column)` は行番号 `std::size_t` と列番号 `int` を受け取り、
  値を返す const 呼び出し可能オブジェクト。行番号は追加順の 0 始まり。
- `env.add(first)`：`[first, columns)` で有効な行を追加し、その行番号を返す。
  `first` は `[0, columns]` かつ非減少。末尾に等しい場合はどの列でも有効にならない。
- `env.query(column)`：有効行の最小値とその行番号を `optional<pair<値の型, size_t>>`
  で返す。同値なら最後に追加された行。有効な行がなければ `nullopt`。

列数が負なら `invalid_argument`、条件を外れた開始列や問い合わせ列なら
`out_of_range`。追加後に有効な要素の値・比較順が変わらないこと。

### 適用条件

古い行 $i$ と新しい行 $j$ の両方が有効な列 $x$ で
$C(j,x) \le C(i,x)$ なら、全ての後続列でもこの不等式を保つこと。
**同値も勝ちとみなす**条件なので、同値のあとに新しい行が負ける入力は使えない。
例えば両行が有効な $x<y$ で
$C(i,x)+C(j,y) \le C(i,y)+C(j,x)$
が成り立つ Monge 行列ならこの条件を満たす。

```cpp
#include "daily/dp/staircase_monge_envelope.hpp"

int main() {
    const int center[]{0, 4};
    eez::daily::StaircaseMongeEnvelope env(6, [&](std::size_t i, int x) {
        const int d = x - center[i];
        return d * d;
    });
    env.add(0);
    env.add(2);
    const auto at_tie = env.query(2);
    const auto before = env.query(1);
    return at_tie && at_tie->second == 1 && before && before->second == 0 ? 0 : 1;
}
```

## アルゴリズムと計算量

各列の最適行が切り替わる位置を区間として持つ。
新しい行で末尾から完全に置き換えられる区間を除き、
残った末尾で最初に新しい行が勝つ位置を二分探索する。
各区間は高々一度引き抜かれる。

定数時間の比較・値計算を仮定し、列数を $n$、行数を $m$ とすると、
追加は償却 $O(\log n)$、問い合わせは $O(\log m)$、
補助空間は $O(m)$。
