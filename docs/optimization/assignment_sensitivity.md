---
title: 割当問題の辺の必須・禁止・費用変更後の最適値
documentation_of: ../../fast/optimization/AssignmentSensitivity.hpp
---

固定の最小費用割当に対し、1 本の辺を強制・禁止・費用変更した場合の最適費用を
繰り返し問い合わせます。各行を相異なる列 1 個に割り当てる長方形の問題です。
変更は毎回元の行列に対して行い、他の問い合わせに累積しません。

## API

ヘッダー: `fast/optimization/AssignmentSensitivity.hpp`
型: `eez::fast::AssignmentSensitivity`

- `AssignmentSensitivity(costs)`:
  `Matrix = std::vector<std::vector<Entry>>`、`Entry = std::optional<long long>` です。
  行数は列数以下で、各行は同じ列数です。
  `std::nullopt` は存在しない辺です。空行列は割当 0 件、費用 0 を返します。
- `optimum() -> std::optional<Cost>`: 元の最適費用です。
  `Cost` は `__int128_t` です。元の行列に全行の割当がなければ `nullopt` です。
- `assignment() -> std::optional<Matching>`: 元の最適割当です。
  `Matching = std::vector<int>` の i 番目が、行 i に割り当てた列番号です。
- `force(i, j)`: 元の辺 (i,j) を必ず採用したときの最小費用です。
  元からその辺がなければ `nullopt` です。
- `forbid(i, j)`: 辺 (i,j) を使わない最小費用です。
- `replace(i, j, w)`: 辺 (i,j) の費用を `w` に置換した場合の最小費用です。
  辺がなかった場合は費用 `w` で挿入します。新しい辺の採用は強制しません。
- `force_assignment(i,j)` / `forbid_assignment(i,j)` /
  `replace_assignment(i,j,w)`: 各変更後の最適割当も復元できます。

変更後に全行の割当が不可能なら `nullopt` です。
**元の行列に全行の割当がない場合は、辺の挿入で修復できる場合も含め、
すべての変更問い合わせが `nullopt`** です。そうした復旧には新たに構築してください。
同じ費用の最適割当が複数ある場合、どれを返すかは指定しません。

費用は負値・`LLONG_MIN`・`LLONG_MAX` も使えます。
元の辺や差分を符号付き 128 bit に拡張してから演算し、
列数が `INT_MAX` 未満なので、割当や交換経路の `O(列数)` 項の和はその範囲に収まります。
未到達の内部番兵との加減算はしません。GCC/Clang の 128 bit 整数拡張が必要です。

不正な行・列番号は `std::out_of_range`、行長の不一致や行数が列数より多い場合は
`std::invalid_argument`、表現できない次元は `std::length_error` です。

## 使用例

輸送先の変更費用などを、元の最適割当を保持したまま比較できます。

```cpp
#include "fast/optimization/AssignmentSensitivity.hpp"
#include <cassert>

int main() {
    using A = eez::fast::AssignmentSensitivity;
    const A::Matrix costs = { {4, 1, std::nullopt}, {2, 4, 3} };
    const A assignment(costs);
    assert(assignment.optimum() == 3);
    assert(assignment.force(0, 0) == 7);
    assert(assignment.forbid(0, 1) == 7);

    // 存在しなかった辺 (0,2) を費用 -5 で使えるようにする。
    assert(assignment.replace(0, 2, -5) == -3);
    assert(assignment.replace_assignment(0, 2, -5) == A::Matching({2, 0}));
    assert(assignment.optimum() == 3);
}
```

## 仕組みと計算量

列数を n とします。追加行に費用 0 のダミーを使って正方形にし、
Hungarian 法で元の最適割当を求めます。
交換グラフの辺 `i→h` は「行 i が、元は行 h の列を取る」という交換で、
辺長は行 i の費用差です。元の割当が最適なので、費用を減らす交換閉路はありません。

変更した辺を使う解は、その辺を含む交換閉路だけを考えれば十分です。
他の閉路は費用を減らさないため、戻しても解が悪くならないからです。
費用差が最小の閉路は、強制辺に対応する 1 辺と、残りの最短経路からなります。
辺を禁止する場合、元の割当がその辺を含まなければ元の費用のままです。
含むなら、その行が別の列を取る最良の閉路を事前に保存します。
費用変更は、新しい費用で使う場合と使わない場合の小さい方です。

Floyd–Warshall では同じ費用なら経路の辺数が少ない方を採用し、
長さ 0 の閉路があっても復元経路が無駄に周回しないようにします。
構築は `O(n³)`、保持領域は `O(n²)` です。
費用問い合わせは `O(1)`、割当の復元は `O(n)` です。

[Library Checker: Assignment](https://judge.yosupo.jp/problem/assignment) 用の
アダプターは元の正方形割当のみを検証します。
強制・禁止・変更の結果と証明用割当は独立した全列挙テストで検証します。

## ローカル計測

Linux、GCC C++20 `-O3 -mno-avx -mno-avx2`、3 回の中央値です。
問い合わせは独立な単一辺の費用変更後の目的値のみで、割当復元は含みません。

| 行列 | 構築 | 変更後の費用の問い合わせ | ピーク RSS |
| --- | ---: | ---: | ---: |
| 密な 160×160 | 約 0.016 秒 | 1,000 件で約 0.012 ms | 約 3 MiB |
| 密な 500×500 | 約 0.47 秒 | 10 万件で約 2.6 ms | 約 18 MiB |
| 疎な 250×500、対角＋約 10% の辺 | 約 0.68 秒 | 10 万件で約 1.7 ms | 約 14 MiB |

160×160 の 1,000 件は、各変更のたびに Hungarian 法をやり直した全結果と一致しました。
その再計算は約 1.67 秒でした。入力の形や計測環境により時間は変わります。
