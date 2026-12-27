---
title: 結果を見て次の挑戦を選ぶときの最大期待得点を求める
documentation_of: ../../daily/algorithm/AdaptiveAttemptBudget.hpp
---

得点・1回の費用・成功率が公開された課題列と予算が与えられる。挑戦結果を見て次の課題を選び、同じ課題の得点は一度だけ受け取るときの最大期待得点を求める。

## API

`eez::daily::adaptive_attempt_budget(tasks,budget)`

最適期待値を long double で返す。未成功の課題への再挑戦を許す。 課題は {非負得点,正の費用,成功率の整数%}。$N\le20$、予算非負、実装は最大 800 万状態。丸め誤差を含む。

**計算量：** $O(2^N N(B+1))$ 時間、$O(2^N(B+1))$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AdaptiveAttemptBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(adaptive_attempt_budget({ {10,1,50} },2)==7.5L);
}
~~~

## 成立する理由

解決済み集合と残り予算が同じなら、過去の試行回数は独立な次の結果に影響しない。各候補について成功・失敗後の最適値の期待値を計算し、停止の 0 と比較する。

**関連問題：** [ABC402E](https://atcoder.jp/contests/abc402/tasks/abc402_e)
