---
title: 道路の閉鎖中に到達可能な最大景品を一度ずつ取り出す
documentation_of: ../../daily/algorithm/RoadClosuresAndPrizeCollection.hpp
---

## 問題

廃止される道路の列と景品回収を時系列で受け取る。各回収では指定駅から届く未回収の最大価値の景品を得る。

## API

`RoadClosuresAndPrizeCollection::solve(prizes, roads, events)`。`Event{Kind::collect, 駅}` または `{Kind::close, 道路ID}`。各駅に非負価値の景品一個。同価値なら番号の小さい駅を優先。道路の閉鎖は各一本につき一回。回収順に `optional<Prize>` を返す。

## 計算量

イベント数 $Q$ のとき、時間 $O((N+M+Q)\log(N+1))$、空間 $O(N+M+Q)$。

## なぜ正しいか

時間を逆にすれば道路は追加されるだけなので、合流履歴を二分木に記録できる。回収イベントが対象にする成分はそのときの合流木の一節点。DFS 順でその下の駅は連続する。順時間で各区間から最大の景品を求め、一点を使用済みにする。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RoadClosuresAndPrizeCollection.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using R=RoadClosuresAndPrizeCollection;
    const std::vector<std::uint32_t> a{3,7}; const std::vector<std::pair<int,int>> e{{0,1}};
    const std::vector<R::Event> q{{R::Kind::collect,0},{R::Kind::close,0},{R::Kind::collect,0}};
    auto z=R::solve(a,e,q);
    assert(z[0]->value==7 && z[1]->value==3);
}
~~~
{% endraw %}
