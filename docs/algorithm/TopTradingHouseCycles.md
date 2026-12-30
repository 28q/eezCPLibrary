---
title: 選好順序付き割当での有向サイクル交換（Top Trading Cycles）
documentation_of: ../../daily/algorithm/TopTradingHouseCycles.hpp
---

各要素 $i$ に初期割当 $i$ と全ての割当先の厳密な選好順がある。未確定の要素から未使用の最上位割当先の初期所有者へ辺を張る。生じる有向閉路の各頂点にその最上位先を割り当て、確定した頂点を除く操作を繰り返す。 全要素の最終割当を返す。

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
