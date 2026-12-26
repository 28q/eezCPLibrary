---
title: 毎日追加される雪山が一斉に溶ける量を計算する
documentation_of: ../../daily/algorithm/DailySnowMelt.hpp
---

各日の朝に雪山が一つ加わり、その日の気温に応じて各山が独立に一定量まで溶ける。日ごとに全山から溶ける量の合計を求める。

## API

`eez::daily::daily_snow_melt(piles,heat)`

日ごとの総融雪量。 体積と一日当たりの融雪上限は非負。長さ・値域不正は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間・$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DailySnowMelt.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=daily_snow_melt({4,2,1},{3,1,2});
    assert(x==std::vector<std::int64_t>({3,2,2}));
}
~~~

## 成立する理由

気温の累積和で各山が満額ずつ溶け続ける最長日数を二分探索する。満額の期間は山数の差分に、最後の端数はその日の値に記録する。最後に差分を累積して日ごとの総量を得る。気温0が連続する場合にも上界探索を使える。

**関連問題：** [CF923B](https://codeforces.com/problemset/problem/923/B)
