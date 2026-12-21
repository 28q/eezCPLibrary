#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MultipleChoiceKnapsack.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/MultipleChoiceKnapsack.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct GroupedKnapsackItem { std::size_t weight;std::int64_t value; };
struct MultipleChoiceKnapsackResult {
    std::int64_t value;
    std::size_t weight;
    std::vector<std::size_t> item;
};

inline std::optional<MultipleChoiceKnapsackResult> multiple_choice_knapsack(
    const std::vector<std::vector<GroupedKnapsackItem>>& groups,std::size_t capacity,bool exact=false) {
    using I=std::int64_t;
    if (capacity==std::numeric_limits<std::size_t>::max())throw std::length_error("grouped knapsack capacity");
    for(const auto& g:groups)if(g.empty())return std::nullopt;
    std::vector<std::optional<I>> old(capacity+1),next(capacity+1);
    std::vector<std::vector<std::size_t>> prev(groups.size(),std::vector<std::size_t>(capacity+1));
    old[0]=0;
    const auto add=[](I x,I y){
        if((y>0&&x>std::numeric_limits<I>::max()-y)||(y<0&&x<std::numeric_limits<I>::min()-y))
            throw std::overflow_error("grouped knapsack value");
        return x+y;
    };
    for(std::size_t i=0;i<groups.size();++i){
        for(auto& x:next)x=std::nullopt;
        for(std::size_t j=0;j<groups[i].size();++j){
            const auto item=groups[i][j];
            if(item.weight>capacity)continue;
            for(std::size_t w=item.weight;w<=capacity;++w)if(old[w-item.weight]){
                const auto x=add(*old[w-item.weight],item.value);
                if(!next[w]||x>*next[w]){next[w]=x;prev[i][w]=j;}
            }
        }
        old.swap(next);
    }
    std::size_t w=capacity;
    if(!exact){
        w=0;
        for(std::size_t i=1;i<=capacity;++i)
            if(old[i]&&(!old[w]||*old[i]>*old[w]))w=i;
    }
    if(!old[w])return std::nullopt;
    MultipleChoiceKnapsackResult result{*old[w],w,std::vector<std::size_t>(groups.size())};
    for(auto i=groups.size();i--;){
        const auto j=prev[i][w];
        result.item[i]=j;w-=groups[i][j].weight;
    }
    return result;
}

} // namespace eez::daily
