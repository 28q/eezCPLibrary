---
title: 先行制約の工程計画とクリティカルパス
documentation_of: ../../daily/graph/CriticalPathSchedule.hpp
---

作業時間・解禁時刻のある作業と先行制約に対し、最短完了時刻、各作業を開始できる最早・最遅時刻、およびクリティカルパスを求める。

作業員数などの同時実行制限はない。各先行制約は前の作業が終わってから次の作業までに必要な待ち時間を指定する。作業番号は $0$ 始まり。時刻は `uint64_t` で、必要な時刻が表現範囲を超えると `std::overflow_error`。
先行制約に閉路があれば `std::invalid_argument`、制約の端点が範囲外なら `std::out_of_range`。同じ二作業間に複数の制約があれば、すべて満たす。所要時間・解禁時刻・待ち時間はいずれも $0$ を許す。

## 問題例

各工程に所要時間と依存関係がある。プロジェクトの最短納期、遅れると納期が遅れる工程、および各工程の余裕を調べる。

## API

`critical_path_schedule(tasks, edges)`。作業は `PrecedenceTask{duration,release}`、制約は `PrecedenceLag{before,after,lag}`。
- `makespan`：全作業を終える最短時刻。作業がなければ $0$。
- `earliest`、`latest`、`slack`：作業ごとの最早開始・最短完了時刻を守る最遅開始・その差。
- `critical_path`：最短完了時刻を決める鎖の作業 ID を時系列順で返す。最初の作業は自身の解禁時刻に始まり、後続は最早開始を決めた先行制約でつながる。作業がある限り、全時刻が $0$ でも空にはならない。
  同点の鎖はすべて列挙せず、平行な先行制約の辺番号は返しません。作業がなければ空です。

## 計算量

時間・領域 $O(1+N+M)$。トポロジカル順に最早開始を、逆順に最遅開始を計算する。前を選んだ情報から一つのクリティカルパスを復元できる。

```cpp
#include "daily/graph/CriticalPathSchedule.hpp"
int main() {
    std::vector<eez::daily::PrecedenceTask> t={ {4,2},{5,0} };
    std::vector<eez::daily::PrecedenceLag> e={ {0,1,1} };
    auto a=eez::daily::critical_path_schedule(t,e);
    return !(a.makespan==12 && a.earliest[1]==7 && a.slack[0]==0);
}
```
