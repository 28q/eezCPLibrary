---
title: 動的重み付き Aho–Corasick
documentation_of: ../../daily/string/weighted_aho_corasick.hpp
---

固定辞書に対してパターンごとの重みを更新し、テキスト中の全出現の重みを合計します。
同じパターンの重なる出現も数えます。辞書内に同じ文字列が複数ある場合は、
入力順の ID ごとに独立に重みを加えます。状態別の重みは文字列 DP にも利用できます。

## API

ヘッダー: `daily/string/weighted_aho_corasick.hpp`
名前空間: `eez::daily`

- `WeightedAhoCorasick(const std::vector<std::string>& patterns)`:
  辞書を構築します。各パターンは小文字 `a`–`z` の空でない文字列、初期重みはすべて 0 です。
  空の辞書も扱えます。辞書と状態 ID は構築後に変わりません。
- `add_weight(std::size_t id, Weight delta)`:
  0 始まりのパターン ID の重みに符号付きの差分を加えます。
- `states() -> int`: 状態数。状態 ID は `[0, states())`、初期状態は 0 です。
- `advance(int state, char c) -> int`: 現在の状態で小文字を 1 文字読み込んだ次の状態を返します。
- `terminal_weight(int state) -> Weight`: 現在の重みで、この状態で末尾一致する全パターンの重みを返します。
- `score(std::string_view text) -> Weight`: 初期状態から読み、各文字位置の末尾一致重みを合計します。
  空文字列の場合は 0 です。
- `snapshot_terminal_weights() -> std::vector<Weight>`:
  全状態の末尾一致重みを状態 ID 順に返します。後続の更新は取得済みの配列に反映されません。

ストリームの途中で重みを変えても状態 ID はそのまま使えます。
更新後の問い合わせには新しい重みが反映されますが、過去に処理した位置の値は遡及して変わりません。
たとえば `ab` を読み進めている途中でパターン `ab` の重みを変え、
次の文字で一致が終了したときは新しい重みを使います。

`Weight` は `std::int64_t` です。問い合わせが返す数学的な値は符号付き 64 bit に収まるものとします。
スナップショットでは全要素にこの条件が必要です。範囲外を検出する API ではありません。
内部加減算は符号なし 64 bit で行うため、Fenwick 木の差分や途中の合計には符号付きオーバーフローが生じません。
空のパターン・範囲外の文字には `std::invalid_argument`、
不正な状態・パターン ID には `std::out_of_range` を送出します。

## 計算量

パターン総長を (M)、パターン数を (P)、状態数を (V) とします。

- 構築: 時間 `O(M + 26V)`、領域 `O(26V + P)`
- 重みの加算・単一状態の重み取得: `O(log(V+1))`
- 1 文字の遷移: `O(1)`
- テキスト全体のスコア: `O(|text| log(V+1))`
- 全状態のスナップショット: `O(V)`

パターンが状態の末尾で一致する条件は、その終端状態が失敗リンク木上で祖先になることです。
したがって、パターン重みの更新は失敗リンク木の部分木への区間加算、
単一状態の重み取得は点問い合わせで実現できます。
一括取得では失敗リンクを BFS 順にたどり、親の合計を子へ伝播します。

[Codeforces 163E](https://codeforces.com/problemset/problem/163/E) は、
各パターンを重み 0 または 1 に限定した応用例です。

### 使用例

```cpp
#include "daily/string/weighted_aho_corasick.hpp"

int main() {
    eez::daily::WeightedAhoCorasick ac({"a", "a", "aa"});
    ac.add_weight(0, 2);
    ac.add_weight(1, -1);
    ac.add_weight(2, 3);
    // a が 3 回、aa が重なって 2 回出現する。
    return ac.score("aaa") == 9 ? 0 : 1;
}
```
