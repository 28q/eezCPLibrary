---
title: 正重み付き等速点の衝突による弱点削除と強点単位減算
documentation_of: ../../daily/algorithm/RobotCollisionSurvivors.hpp
---

## 問題

数直線に初期位置・方向・正の体力を持つロボットがいる。等速で向かい合って衝突すると弱い方が消え、強い方は体力を1失い、同体力なら両方消える。最終の全体力を求める。

## API

`robot_collision_survivors(p,right,health)` は入力番号ごとの残存体力（消滅は0）を返す。

位置は相異なる int32_t。right は右向き1・左向き0。生き残ったロボットは方向を保つ。体力と答えは uint32_t。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

位置順に見る。左向きのロボットが最初に会えるのは、それまでに残っている最も右の右向きロボットだけである。右向きをスタックに置いて衝突規則を適用すると、1回の衝突ごとに少なくとも1体が消えて以後処理不要になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RobotCollisionSurvivors.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> x{1,3},r{1,0};std::vector<std::uint32_t> h{5,2};
    auto s=robot_collision_survivors(x,r,h);assert(s[0]==4 && s[1]==0);
}
~~~
{% endraw %}
