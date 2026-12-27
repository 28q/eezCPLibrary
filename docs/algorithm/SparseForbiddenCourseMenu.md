---
title: 隣の品と相容れない組が疎なコースから、全段一品ずつの最安メニューを選ぶ
documentation_of: ../../daily/algorithm/SparseForbiddenCourseMenu.hpp
---

各段に料理候補と料金があり、隣接する二段の間だけに禁止組が列挙される。各段から一つずつ選ぶ。 禁止組を避ける最小総額と段ごとの選択添字を返す。無理なら解なし。

## API

`sparse_forbidden_course_menu(prices,forbidden)`。禁止組は前段・次段の0始まり添字。段数10万以下、価格は非負32ビット。

~~~cpp
#include "daily/algorithm/SparseForbiddenCourseMenu.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint32_t>>a{ {1,4},{2,6},{3} };std::vector<std::vector<std::pair<std::size_t,std::size_t>>>f(2);f[0].emplace_back(0,0);assert(sparse_forbidden_course_menu(a,f)->cost==9);
}
~~~

## 正当性と計算量

各候補で終わる最安費用を求める。前段の候補を費用順に並べ、次段の各候補に禁止された前段だけを一時刻印して、費用順の先頭から最初の非禁止候補を選ぶ。飛ばすたび異なる禁止辺を一つ消費するため、密な許可辺を展開しない。

総候補数 $N$、禁止入力数 $E$、段数 $L$ で時間 $O(L+N\log(N+2)+E)$、空間 $O(L+N+E)$。
