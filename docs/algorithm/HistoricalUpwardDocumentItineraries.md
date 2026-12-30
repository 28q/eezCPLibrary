---
title: 親辺の逐次追加と過去時点の祖先関係クエリ
documentation_of: ../../daily/algorithm/HistoricalUpwardDocumentItineraries.hpp
---

## 問題

親リンクが後から追加される組織で、文書は発送時の全祖先を上る。指定した文書がある駅を実際に経由したかを、発送後の照会に答える。

## API

`HistoricalUpwardDocumentItineraries::solve(n, events)`。`Event::link(child,parent)` はまだ親のない駅に親を設定し、`dispatch(sender)` は 0 始まりで新しい文書 ID を採番、`ask(station,doc)` は既に発送済みの文書について照会する。閉路と二重親は例外。

## 計算量

時間 $O((N+Q)\alpha(N))$、空間 $O(N+Q)$。

## なぜ正しいか

親は一度決まると変わらないので、発送時の文書の経路は最終森の「発送元から当時の成分の根まで」の区間になる。Union-Find で当時の根を発送ごとに記録し、最終森の DFS 区間で照会駅がこの二点の間の祖先かを確認する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/HistoricalUpwardDocumentItineraries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using R=HistoricalUpwardDocumentItineraries; using E=R::Event;
    const std::vector<E> e{E::link(1,0),E::dispatch(1),E::link(0,2),E::ask(0,0),E::ask(2,0)};
    assert((R::solve(3,e)==std::vector<bool>{true,false}));
}
~~~
{% endraw %}
