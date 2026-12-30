---
title: 重み付きマトロイド交差の要素数別最大重み
documentation_of: ../../fast/optimization/WeightedMatroidIntersection.hpp
---

同じ台集合に定義した 2 個のマトロイドに対し、両方で独立な集合の
最大重みと実際の要素 ID を、実現可能な個数ごとに求めます。
負の重みがあっても、全体で最大の重みを取る個数で打ち切ることはありません。
二部マッチングなら、両側の「各頂点に接する辺を高々 1 本選ぶ」分割マトロイドを使えます。

## API

ヘッダー: `fast/optimization/WeightedMatroidIntersection.hpp`
名前空間: `eez::fast::matroid`

- `weighted_intersection(weight, oracle1, oracle2, cap = INT_MAX)`:
  `weight` は `const std::vector<long long>&`、要素 ID は `[0, weight.size())` です。
  結果は `std::vector<WeightedSet>` で、添字が要素数です。
  各要素は `weight`（`__int128_t`）と `ids`（昇順の `std::vector<int>`）を持ちます。
  要素数 0 の結果を必ず含み、最大実現数または `cap` まで連続して返します。
- 各オラクルは `oracle(const std::vector<int>& chosen, int n)` で呼ばれ、
  要素 ID 順の長さ n の `std::vector<Exchange>` を返します。
  `chosen` は現在の共通独立集合です。すでに選ばれている ID の行は無視します。
  未選択 x の行で `addable` は「x を足すだけで独立」、`remove` は
  「x を足す代わりに取り除けば独立になる、選択済み ID 全部」です。
  `addable=true` のときは任意の選択済み ID と交換できるので
  `remove` は使いません。単独でも選べないループは両方を空にします。
- `from_independent(predicate)`: ID ベクトルを受けて独立なら真を返す
  述語からオラクルを作ります。述語に渡る ID の順序は一定ではありません。
  追加を先に試し、追加できない場合だけ各要素を 1 個交換して調べます。
  単独で呼ぶときも `chosen` はそのマトロイドの独立集合である必要があります。

オラクルは**本物のマトロイド**を定義し、除去候補を重複なくすべて返す必要があります。
これは一般の独立性制約の交差には使えません。
負の `cap`、違う行数、扱われる除去行に選択されていない ID や範囲外 ID が
含まれる場合は `std::invalid_argument` です。
`n > INT_MAX` は `std::length_error` です。
マトロイドの公理そのものや交換可能性の正しさは検査しません。
同じ重みの複数の最適解からどれを選ぶかは保証しません。

GCC / Clang の符号付き 128 bit 整数拡張を使います。
重みには負値や `LLONG_MIN`、`LLONG_MAX` を指定できます。
負号を取る前に拡張するため、経路コストと集合の和は 128 bit で正確に計算します。

## 使用例

重み付き二部マッチングの個数別最大重みです。辺番号が要素 ID になります。

```cpp
#include "fast/optimization/WeightedMatroidIntersection.hpp"
#include <array>
#include <cassert>

int main() {
    using namespace eez::fast::matroid;
    const std::vector<long long> weight = {9, 6, 5, -20};
    auto at_most_one = [](std::array<int, 4> side) {
        return from_independent([side](const std::vector<int>& ids) {
            std::array<bool, 2> used = {false, false};
            for (int id : ids) {
                if (used[side[id]]) return false;
                used[side[id]] = true;
            }
            return true;
        });
    };
    const auto answers = weighted_intersection(
        weight, at_most_one({0, 0, 1, 1}), at_most_one({0, 1, 0, 1}));
    assert(answers.size() == 3 && answers[1].weight == 9);
    assert(answers[2].weight == 11 && answers[2].ids == std::vector<int>({1, 2}));
}
```

## 仕組みと計算量

今の個数で重み最大の独立集合を保ちます。交換グラフでは第 1 マトロイドの交換を
選択済み→未選択、第 2 を未選択→選択済みの有向辺にします。
第 1 に単独追加できる要素が始点、第 2 に単独追加できる要素が終点です。
頂点コストは選択済みなら重み、未選択なら重みの負値です。
負閉路は存在せず、最小コストの中で**辺数最小**の増加路を反転すると、
1 個多い個数で重み最大の共通独立集合になります。単独の要素も増加路です。
同コストで長い路を選ぶと独立性を壊す場合があるため、辺数の比較は必須です。

始点に入る辺と終点から出る辺は構築しません。別の始点へ入る前の接頭路は
最初の始点への交換が常に可能なので閉路にでき、負閉路がないことから
その接頭辞のコストは非負です。そこを省くとコストが下がるか辺数が減ります。
終点を通り過ぎる接尾路も対称的に不要です。
これは単独追加可能な要素が**どの選択済み要素とも交換できる**ことを使った省略です。

参考: Alexander Schrijver,
[*Combinatorial Optimization*, §§41.2–41.3, Theorems 41.3, 41.5–41.7](https://page.math.tu-berlin.de/~felsner/Lehre/SemMatS/Literatur/Schrijver-41%3AMatIntersection.pdf)。

n を台集合の大きさ、R を到達した個数、i を増加前の個数、
`E_i` を実際に作る交換辺数とします。Bellman–Ford の 1 回の二方向走査で
2 辺ぶん進み、各増加は最悪 i 回の走査で終わります。
オラクル自身のコストを除き 1 回の増加は `O(n + (i+1)E_i)`。
`E_i = O(i(n-i))` のため、総時間の最悪は `O(n(R+1)^3)`、
保持する証明用集合を含む領域は `O(n(R+1))` です。
`from_independent` は 1 回の増加で最大 `O(n(i+1))` 回の述語呼び出しがあり、
大きい入力では一括交換オラクルを推奨します。

## ローカル計測

分割マトロイドとグラフの森を表すマトロイドを組み合わせ、無作為な重みで
全個数の最適解と証明用集合を求めました。GCC C++20、
`-O3 -mno-avx -mno-avx2` の Linux 上での参考値です。

| 要素数 / 到達個数 | 一括オラクル | 比較対象 |
| --- | ---: | --- |
| 180 / 54 | 約 1.4 ms | 述語を使う版は約 30 ms |
| 1,200 / 274 | 約 0.07–0.08 秒 | 交換辺を省かない同構成は約 0.57 秒 |
| 2,400 / 549 | 約 0.35–0.41 秒 | 交換辺を省かない同構成は約 4.75 秒 |

速度はオラクルの実装・交換グラフの密度・到達個数に依存します。
