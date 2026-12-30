---
title: 共有加算速度で各成分を連続時間消費から維持する最大時刻
documentation_of: ../../daily/algorithm/SharedChargerOperatingTime.hpp
---

## 問題

各装置の正の消費速度と初期蓄電量、任意に時間配分できる共通の充電速度が与えられる。全装置を同時に動かし続けられる時間の上限を求める。

## API

`limit(devices, power)`。各 `Device{usage, reserve}` は正の整数で、共通の連続充電速度 `power` は非負。有限なら時間の分子・分母を返し、無期限なら `nullopt`。充電先の切替に費用・時間はかからない。

## 計算量

時間 $O(N\log N+N\log U)$、空間 $O(N)$。$U$ は分数比較の整数上限。

## なぜ正しいか

時刻 $t$ までに必要な外部充電量は $\sum_i\max(0,a_it-b_i)$。これが $pt$ 以下なら期限順に充電時間を配分できる（各時刻の必要量の比は単調非減少）。初期分を使い切るまでの時刻 $b_i/a_i$ 順に並べ、既に不足する群の使用量和 $A$ と初期分和 $B$ を持つ。不足群が変わらない区間では境界が $B/(A-p)$ で求まり、分数のまま判定できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SharedChargerOperatingTime.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=SharedChargerOperatingTime;std::vector<P::Device>d{{2,2},{2,1000}};
    auto a=P::limit(d,1);assert(a && a->first==2 && a->second==1);
}
~~~
{% endraw %}
