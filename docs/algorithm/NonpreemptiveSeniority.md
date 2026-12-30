---
title: 到着時刻付き非割込優先順スケジューリングの開始時刻
documentation_of: ../../daily/algorithm/NonpreemptiveSeniority.hpp
---

## 問題

到着時刻と所要時間をもつ客を、空いた窓口が到着済み客のうち最も先任の順に受け付ける。処理は中断できないとき、全員の開始時刻と最大待ち時間を求める。

## API

`nonpreemptive_seniority(jobs)` の入力順は先任順で、各入力は非負32ビットの `(到着,所要)`。`start[i]` は元の番号の開始時刻。空入力は最大待ち時間0。

## 計算量

$N$ 人を $O(N\log N)$ 時間、$O(N)$ 領域で処理する。

## なぜ正しいか

窓口が次の人を呼べる時刻までの到着をすべて先任ヒープへ追加する。空なら最も早い次の到着まで進める。次の担当はヒープ最小番号で一意になり、その終了まで他の処理を始められない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NonpreemptiveSeniority.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<unsigned,unsigned>> jobs{{3,2},{0,7},{1,3}};
    auto p=nonpreemptive_seniority(jobs);assert(p.start[0]==7 && p.max_wait==8);
}
~~~
{% endraw %}
