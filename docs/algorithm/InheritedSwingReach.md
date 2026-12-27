---
title: 手前から受け継いだ幅で進む振り子支点の到達判定
documentation_of: ../../daily/algorithm/InheritedSwingReach.hpp
---

## 問題

昇順の支点座標と各長さが与えられる。最初の支点からその座標だけ進め、支点 $i$ から届く先の $j$ での次の移動幅は長さと座標差の小さい方とする。指定終点に到達できるか求める。

## API

`reaches(supports, goal)` は、正で狭義昇順の `(座標, 長さ)` と、最後の支点より先の終点に対する到達可否。最初の長さはその座標以上とする。座標・長さ・終点はいずれも `uint64_t`。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

支点 $j$ に届く先行支点のうち最も左のものが、長さ制限を加えても最大の可動幅を渡す。到達済み支点を順に並べ、現在位置に届かなくなった先頭を除く。それらは今後さらに右の支点にも届かないため捨ててよい。座標に幅を加算せず差を比較し、最大座標付近でも桁あふれしない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/InheritedSwingReach.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<InheritedSwingReach::Support> v{{4,9},{7,6},{10,3}};
    assert(InheritedSwingReach::reaches(v,13));
}
~~~
{% endraw %}
