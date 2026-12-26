---
title: 一つのレビューが同じ論文を二度引用しない条件で H 指数を上げる
documentation_of: ../../daily/algorithm/ReviewCitationIndex.hpp
---

論文の現在引用数と、追加レビュー $K$ 本が与えられる。各レビューは相異なる論文を高々 $L$ 本選び、それぞれを一度引用する。 実現できる最大の H 指数を求める。

## API

`maximum_review_h_index(citations,k,l)` は最大の $h$（少なくとも $h$ 本が $h$ 引用以上）を返す。入力は非負32ビット、論文数は $2^{32}-1$ 未満。

~~~cpp
#include "daily/algorithm/ReviewCitationIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> c{1,2,2,0};
    assert(maximum_review_h_index(c,2,2)==3);
}
~~~

## 正当性と計算量

目標 $h$ には上位 $h$ 本を使えば不足が最も少ない。各論文の不足数が $K$ 以下、かつ不足総数が $KL$ 以下であることが必要。十分性は不足引用を論文ごとに連続して $K$ 本のレビューへ巡回配分すればよい。1 論文の長さは $K$ 以下なので同じレビューと重複せず、全レビューの本数差は最大 1 で上限を満たす。

論文数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
