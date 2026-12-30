---
title: 前提要素集合付き規則の反復適用による閉包と適用順序
documentation_of: ../../daily/algorithm/ReusableRecipeUnlocks.hpp
---

最初から使える材料の集合があり、それぞれの料理には必要な材料リストが一つある。材料は使っても減らず、完成した料理も以後の材料にできる。 使えるようになる全品と新しく作った料理の順番を求める。

## API

`reusable_recipe_unlocks(items,rules,supplies)`。品は0始まり、同じ品に二つのレシピを登録するのは不正。同一材料の重複記載は許す。結果 `available` は初期支給を含み、`produced` は新しく作った品だけを表す。

~~~cpp
#include "daily/algorithm/ReusableRecipeUnlocks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<ReusableRecipe> r{ {2,{0,1}},{3,{2,1}},{4,{4}} }; std::vector<std::size_t>s{0,1}; auto a=reusable_recipe_unlocks(5,r,s); assert(a.available[3] && !a.available[4] && a.produced.size()==2);
}
~~~

## 正当性と計算量

各レシピの未確認材料数と、各材料が現れるレシピの逆リストを持つ。品が初めて利用可能になった時だけ逆リストをたどる。未確認数が0のときだけ完成するので出力順は合法。止まった後に未達の料理は少なくとも一つ未達材料を持ち、残りだけで新たに始めることはできない。

品数 $V$・レシピ数 $R$・材料記載総数 $E$・初期支給の長さ $S$ として時間 $O(V+R+E+S)$、空間 $O(V+R+E)$。
