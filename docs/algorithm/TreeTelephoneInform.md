---
title: 1対1の通話で木の指定頂点に伝言する
documentation_of: ../../daily/algorithm/TreeTelephoneInform.hpp
---

## 問題

根だけが情報を持つ木と対象頂点集合が与えられる。各ラウンドで既知の人が隣の1人に電話できるとき、全対象に知らせる最小ラウンド数を求める。

## API

`tree_telephone_inform(parent,required)` は最小ラウンド数・各通話の時刻と両端を返す。

required は0/1。返り値の calls は (1始まりのラウンド, 発信元, 受信先)。列挙順は時刻順とは限らない。受信者は次のラウンドから発信できる。

親配列は0始まりで、根だけ `-1` とする。空の木、閉路、範囲外の親は `invalid_argument`。

## 計算量

$N$ は頂点数。 時間 $O(N\log N)$、補助領域 $O(N)$。

## なぜ正しいか

根から対象に至る辺以外は不要。子に連絡したあと残る時間を後順で求め、その時間が長い子から発信する。隣り合う2件の発信を入れ替えると、長いほうを先にしても終了時刻は増えない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeTelephoneInform.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> parent{-1,0,0,1}, target{0,0,1,1};
    auto s=tree_telephone_inform(parent,target);
    assert(s.rounds==2 && s.calls.size()==3);
}
~~~
{% endraw %}
