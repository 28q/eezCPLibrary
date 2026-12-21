---
title: 定員付き二部安定マッチング (CapacitatedStableMatching)
documentation_of: ../../daily/graph/CapacitatedStableMatching.hpp
---

応募者と受入先の希望順位、および各受入先の定員が与えられる。互いに現在より有利な組を作れる応募者と受入先が残らない割当を求める。

## 問題例

研究室の定員と教員・学生の希望順位に従い、学生にとって最も有利な安定配属を決める。

## API

- `capacitated_stable_matching(resident_preference,facility_preference,capacity)` に希望順の ID 列を渡す。各列は順位の高い順で、同順位・重複なし。
- 相互に列挙した組だけを許可する。片方のリストにあるだけの組は無視する。
  応募者は許可先なら未配属より好み、受入先は許可された応募者を空席より優先する。
- `resident_match[r]` は応募者の配属先 ID、未配属は `-1`。
- `assigned[f]` は受入先が採用した応募者を、その受入先の希望順に並べた列。
- 安定な割当のうち各応募者にとって最良の割当を返す。定員 0 と不完全リスト、空の側を許す。定員が応募者数を超えても構わず、空席数に比例した領域は確保しない。全応募者を配属できるとは限らない。
- 定員列の長さ不一致と同じリスト内の ID 重複は `std::invalid_argument`、範囲外の希望 ID は `std::out_of_range`。定員 0 の受入先についても希望列は検査します。

## 計算量

時間 $O(N+P\log N)$、領域 $O(N+P)$。総人数が $1$ 以下では空でない有効な希望順位列がなく、処理は定数時間。
$N$ は応募者数と受入先数の和、$P$ は両側の希望順位列の総要素数です。 C++20、AVX2 不要です。

応募者が希望順に申し込み、各受入先が定員まで好み順に仮採用する。定員に達したら最も順位が低い仮採用者と比較する。

```cpp
#include "daily/graph/CapacitatedStableMatching.hpp"

#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::vector<int>> applicants{ {0, 1}, {0}, {0} };
    const std::vector<std::vector<int>> facilities{ {2, 1, 0}, {0} };
    const std::vector<std::size_t> quota{2, 1};
    const auto x = capacitated_stable_matching(applicants, facilities, quota);
    assert((x.resident_match == std::vector<int>{1, 0, 0}));
}
```
