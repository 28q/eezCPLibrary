---
title: 二値状態の設定イベントと一成分解除イベントの目標状態到達判定
documentation_of: ../../daily/algorithm/LakeDrainCompletion.hpp
---

## 問題

各池の初期・最終の満水フラグと、降雨日・排水可能日の列が与えられる。満水の池への雨を一度も起こさず、各排水日に高々1池を空にして目標状態を作れるか求める。

## API

`lake_drain_completion(initially_full,finally_full,rain)` は可否・各日の排水対象を返す。

rain の −1 は自由な排水日、それ以外は0始まりの池番号。戻り値の各成分は実際に満水から空にする池、または −1（雨または何もしない）。初期に満水・最後も満水の指定も扱う。

## 計算量

$N$ は池数、$D$ は日数。 時間 $O((N+D)\log(N+D+1))$、領域 $O(N+D)$。

## なぜ正しいか

連続する満水イベントの間には必ず1回の排水が必要。雨を日順に処理し、直前の満水化より後にある最初の空き排水日を取ると、他の期限つき作業に後の日を残せる。最終的に空にする池も同様に各々の最後の満水化以降の空き日へ割り当てる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LakeDrainCompletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0},q{0,1},d{-1,1};
    auto s=lake_drain_completion(p,q,d);assert(s && (*s)[0]==0);
}
~~~
{% endraw %}
