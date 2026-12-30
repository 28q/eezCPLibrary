---
title: 指定ペアすべての集合を共通要素付きにする単一ラベルの最少追加
documentation_of: ../../daily/algorithm/TeachOneSharedLanguage.hpp
---

各人が習得済みの言語集合と、会話したい友人対がある。全計画で一つだけ言語を選び、任意の人に追加で教えられる。 全友人対が共通語を持つための最少人数、選ぶ言語、教える人の一覧を返す。

## API

`teach_one_shared_language(language_count,known,friends)`。人・言語は0始まり。既に全対が会話できるとき `language` は未設定、教える人は空。言語が0で不可能なら `nullopt`。

~~~cpp
#include "daily/algorithm/TeachOneSharedLanguage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::size_t>> a{ {0},{1},{0,1} }; std::vector<std::pair<std::size_t,std::size_t>> f{ {0,1},{1,2} }; auto p=teach_one_shared_language(2,a,f); assert(p && p->teach.size()==1);
}
~~~

## 正当性と計算量

既に共通語がある対には教えなくてよい。残りの各対の両端は最終的に選んだ一言語を両方が持つしかない。したがって端点集合だけを集め、もともと知っている端点数が最大の言語を選べば、残る未習得者への授業が必要十分。

人・言語・対を $N,L,E$、既習言語記載を $S$、一人当たり最大言語数を $D$ として時間 $O(N+L+S\log(D+2)+ED)$、空間 $O(N+L+S)$。
