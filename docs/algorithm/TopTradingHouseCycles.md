---
title: 各人が現在の第一希望を指して住宅をサイクル交換する
documentation_of: ../../daily/algorithm/TopTradingHouseCycles.hpp
---

各人 $i$ が物件 $i$ を初めに所有し、全物件の厳密な希望順位を指定する。未決定の各人は残っている第一希望を指す。所有者への矢印が作る全サイクルで希望をかなえ、決定者とその所有物件を除く。 全ラウンド完了後の物件配分を返す。

## API

`top_trading_houses(preferences)` は人ごとの物件番号。各順位リストは $0,\ldots,N-1$ の順列であること。異なる所有者IDの場合は先に物件を初期所有者順に振り直す。

~~~cpp
#include "daily/algorithm/TopTradingHouseCycles.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::size_t>> r{ {1,0,2},{0,2,1},{0,1,2} }; auto a=top_trading_houses(r);
    assert((a==std::vector<std::size_t>{1,0,2}));
}
~~~

## 正当性と計算量

各ラウンドの矢印は残存所有者集合上の写像であり、有限非空ならサイクルが存在する。入次数 0 の頂点を順次取り除くと、サイクル上の頂点だけが残る。それらを同時に確定し、次回は消えた物件を各順位リストの先頭から読み飛ばす。順位カーソルは単調。

時間 $O(N^2)$、入力を除く追加空間 $O(N)$。
