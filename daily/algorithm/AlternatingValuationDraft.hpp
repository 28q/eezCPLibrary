#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingValuationDraft.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingValuationDraft.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct DraftValuations {std::uint32_t first,second;};
struct ValuationDraftPlan {std::int64_t score_difference=0;std::vector<std::size_t> order;};
inline ValuationDraftPlan alternating_valuation_draft(std::span<const DraftValuations> items){
    if(items.size()>UINT32_MAX)throw std::length_error("too many items");
    ValuationDraftPlan p;p.order.resize(items.size());std::iota(p.order.begin(),p.order.end(),std::size_t{0});
    auto val=[&](auto i){return std::uint64_t(items[i].first)+items[i].second;};
    std::sort(p.order.begin(),p.order.end(),[&](auto i,auto j){return val(i)>val(j);});
    for(std::size_t i=0;i<p.order.size();++i){auto x=items[p.order[i]];p.score_difference+=i%2?-std::int64_t(x.second):std::int64_t(x.first);}
    return p;
}
} // namespace eez::daily
