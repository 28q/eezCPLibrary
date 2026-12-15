---
title: 有効期間付きの追加・削除をオフライン処理する (OfflineLifetimes)
documentation_of: ../../daily/algorithm/OfflineLifetimes.hpp
---

イベントごとの有効期間が分かっているときに、各時刻で有効なイベントを
状態にまとめて反映する枠組みです。状態の更新と巻き戻しを定義すれば、
任意のイベントを直接削除する処理は不要です。
例えば、辺の追加・削除と頂点値の加算を含む連結成分クエリを処理できます。

```cpp
#include "daily/algorithm/OfflineLifetimes.hpp"

struct State {
    int count = 5;
    std::vector<int> out;
    int snapshot() const { return count; }
    void apply(int) { ++count; }
    void rollback(int mark) { count = mark; }
    void answer(int) { out.push_back(count); }
};

int main() {
    std::vector<eez::daily::Lifetime> events;
    events.push_back({0, 2, 11});
    events.push_back({1, 3, 11}); // 同じ ID でも別の発生として数える
    State s;
    eez::daily::run_lifetimes(3, events, s);
    return s.count != 5 || s.out != std::vector<int>{6, 7, 6};
}
```

## API

名前空間は `eez::daily` です。

- `Lifetime{int begin, int end, int id}`: イベント ID と半開の有効期間 `[begin,end)`。
  空の期間は無視し、同じ ID の期間が重なれば発生ごとに 1 回適用します。
- `run_lifetimes(int times, std::span<const Lifetime> events, State& state)`:
  開始時の状態を基準にして、各時刻 0 以上 `times` 未満で 1 回ずつ答えを記録します。
  `0 <= begin <= end <= times` を満たしてください。

| メソッド | 意味 |
| --- | --- |
| `snapshot()` | 現在の状態へ戻るための印を値で返す |
| `apply(int id)` | イベント ID を 1 回適用 |
| `rollback(mark)` | 印の状態まで巻き戻す |
| `answer(int t)` | 現在の状態から時刻 t の答えを記録 |

答えは有効イベントの適用順に依存しない必要があります。
適用順は入力順でもイベントの開始時刻順でもありません。
`answer` は状態や復元用の履歴を変更せず、出力を巻き戻しの対象外に残します。
正常終了時には開始時の状態へ戻り、記録済みの答えは残ります。
コールバックが例外を送出した場合、状態の復元は保証されません。

## 仕組みと計算量

イベントの有効期間を時間軸のセグメント木の節に分けて保持します。
節を訪れたらその節のイベントを適用し、子をすべて処理してから巻き戻します。
時刻に対応する葉では、その時刻を含む各イベントが根から葉までの経路上に
ちょうど 1 回現れます。葉を左から処理するので `answer` は時刻順に呼ばれます。

時刻の数 T、期間の数 I に対し、状態操作を除いた時間と追加領域は
O(T + I log(T + 1)) です。再帰の深さは O(log(T + 1)) です。
C++20 で動作し、AVX2 は不要です。
