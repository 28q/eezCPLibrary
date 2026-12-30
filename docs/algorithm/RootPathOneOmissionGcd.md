---
title: 根パスから高々一頂点を除く GCD の最大値
documentation_of: ../../daily/algorithm/RootPathOneOmissionGcd.hpp
---

## 問題

各頂点に正整数がある。根から各頂点までの道上で高々一値を除いた最大の総 GCD を求める。

## API

`maximum(parent,labels)` は正の32ビットラベルを受け取る。除かない選択も許す。

## 計算量

根の値 \(A\) の約数の個数を \(D\)、最大ラベルを \(V\) として時間 \(O(\sqrt A+N(D+\log V))\)、空間 \(O(N+D)\)。

## なぜ正しいか

根を除く場合は残りの道のGCDを親から更新する。根を残す場合、答えの候補は根の約数に限られる。各約数で割れない道上の値が一つ以下なら、その値を除いて達成できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RootPathOneOmissionGcd.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto v=RootPathOneOmissionGcd::maximum({-1,0,1},{6,10,15});
    assert(v[2]==5);
}
~~~
{% endraw %}
