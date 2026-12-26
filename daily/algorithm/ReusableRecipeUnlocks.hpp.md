---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_11.cpp
    title: tests/multiset_expansion_11.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_11_samples.cpp
    title: tests/multiset_expansion_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReusableRecipeUnlocks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReusableRecipeUnlocks.hpp
  bundledCode: "#line 2 \"daily/algorithm/ReusableRecipeUnlocks.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReusableRecipeUnlocks.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct ReusableRecipe{std::size_t output;std::vector<std::size_t>\
    \ inputs;};\nstruct RecipeUnlockList{std::vector<bool> available;std::vector<std::size_t>\
    \ produced;};\ninline RecipeUnlockList reusable_recipe_unlocks(std::size_t items,std::span<const\
    \ ReusableRecipe> rules,std::span<const std::size_t> supplies){\n    std::vector<bool>\
    \ declared(items);std::vector<std::vector<std::size_t>> used(items);std::vector<std::size_t>\
    \ missing(rules.size());\n    for(std::size_t r=0;r<rules.size();++r){auto const&[out,in]=rules[r];if(out>=items||declared[out])throw\
    \ std::invalid_argument(\"unique recipe per registered item\");declared[out]=true;missing[r]=in.size();for(auto\
    \ x:in){if(x>=items)throw std::out_of_range(\"ingredient\");used[x].push_back(r);}}\n\
    \    RecipeUnlockList result{std::vector<bool>(items),{}};std::vector<std::size_t>\
    \ queue;\n    auto activate=[&](std::size_t x,bool made){if(!result.available[x]){result.available[x]=true;queue.push_back(x);if(made)result.produced.push_back(x);}};\n\
    \    for(auto x:supplies){if(x>=items)throw std::out_of_range(\"supply\");activate(x,false);}for(std::size_t\
    \ r=0;r<rules.size();++r)if(!missing[r])activate(rules[r].output,true);\n    for(std::size_t\
    \ i=0;i<queue.size();++i)for(auto r:used[queue[i]])if(!--missing[r])activate(rules[r].output,true);\n\
    \    return result;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReusableRecipeUnlocks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReusableRecipeUnlocks.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct ReusableRecipe{std::size_t output;std::vector<std::size_t>\
    \ inputs;};\nstruct RecipeUnlockList{std::vector<bool> available;std::vector<std::size_t>\
    \ produced;};\ninline RecipeUnlockList reusable_recipe_unlocks(std::size_t items,std::span<const\
    \ ReusableRecipe> rules,std::span<const std::size_t> supplies){\n    std::vector<bool>\
    \ declared(items);std::vector<std::vector<std::size_t>> used(items);std::vector<std::size_t>\
    \ missing(rules.size());\n    for(std::size_t r=0;r<rules.size();++r){auto const&[out,in]=rules[r];if(out>=items||declared[out])throw\
    \ std::invalid_argument(\"unique recipe per registered item\");declared[out]=true;missing[r]=in.size();for(auto\
    \ x:in){if(x>=items)throw std::out_of_range(\"ingredient\");used[x].push_back(r);}}\n\
    \    RecipeUnlockList result{std::vector<bool>(items),{}};std::vector<std::size_t>\
    \ queue;\n    auto activate=[&](std::size_t x,bool made){if(!result.available[x]){result.available[x]=true;queue.push_back(x);if(made)result.produced.push_back(x);}};\n\
    \    for(auto x:supplies){if(x>=items)throw std::out_of_range(\"supply\");activate(x,false);}for(std::size_t\
    \ r=0;r<rules.size();++r)if(!missing[r])activate(rules[r].output,true);\n    for(std::size_t\
    \ i=0;i<queue.size();++i)for(auto r:used[queue[i]])if(!--missing[r])activate(rules[r].output,true);\n\
    \    return result;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReusableRecipeUnlocks.hpp
  requiredBy:
  - tests/multiset_expansion_11.cpp
  - tests/multiset_expansion_11_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReusableRecipeUnlocks.hpp
layout: document
title: "\u6750\u6599\u3092\u6D88\u8CBB\u305B\u305A\u306B\u4F5C\u308C\u308B\u6599\u7406\
  \u3092\u9806\u756A\u306B\u89E3\u653E\u3059\u308B"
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
