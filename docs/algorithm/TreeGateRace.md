---
title: 根葉パスと固定祖先パスの先着時刻に応じた頂点報酬最大化
documentation_of: ../../daily/algorithm/TreeGateRace.hpp
---

## 問題


木上で一方は根から葉へのパス、もう一方は指定頂点から根へのパスを、それぞれ1時刻に1辺ずつ進む。各頂点の報酬は先着した側が全額、同時到着なら半額を得る。 根から葉へ進む側の最大報酬の2倍 `reward_twice` と実際のパス `path` を返す。

## API

`tree_gate_race(parent,reward,rival)` は最大利益の2倍 reward_twice と実際の根から葉への pathを返す。

待機不可。負の報酬は通行費。奇数や負値の同着も浮動小数点を使わず表す。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

相手の訪問時刻は祖先列上で一意。主人公の訪問時刻も深さで一意なので、各頂点の有効報酬を先に決め、根から葉までの最大経路和を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeGateRace.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto x=tree_gate_race(std::vector<int>{-1,0,1},std::vector<int>{4,6,8},2); assert(x.reward_twice==14);
}
~~~
{% endraw %}
