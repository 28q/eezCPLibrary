#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReusableRecipeUnlocks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReusableRecipeUnlocks.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ReusableRecipe{std::size_t output;std::vector<std::size_t> inputs;};
struct RecipeUnlockList{std::vector<bool> available;std::vector<std::size_t> produced;};
inline RecipeUnlockList reusable_recipe_unlocks(std::size_t items,std::span<const ReusableRecipe> rules,std::span<const std::size_t> supplies){
    std::vector<bool> declared(items);std::vector<std::vector<std::size_t>> used(items);std::vector<std::size_t> missing(rules.size());
    for(std::size_t r=0;r<rules.size();++r){auto const&[out,in]=rules[r];if(out>=items||declared[out])throw std::invalid_argument("unique recipe per registered item");declared[out]=true;missing[r]=in.size();for(auto x:in){if(x>=items)throw std::out_of_range("ingredient");used[x].push_back(r);}}
    RecipeUnlockList result{std::vector<bool>(items),{}};std::vector<std::size_t> queue;
    auto activate=[&](std::size_t x,bool made){if(!result.available[x]){result.available[x]=true;queue.push_back(x);if(made)result.produced.push_back(x);}};
    for(auto x:supplies){if(x>=items)throw std::out_of_range("supply");activate(x,false);}for(std::size_t r=0;r<rules.size();++r)if(!missing[r])activate(rules[r].output,true);
    for(std::size_t i=0;i<queue.size();++i)for(auto r:used[queue[i]])if(!--missing[r])activate(rules[r].output,true);
    return result;
}
} // namespace eez::daily
