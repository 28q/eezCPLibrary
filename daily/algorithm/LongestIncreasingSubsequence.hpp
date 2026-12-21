#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestIncreasingSubsequence.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestIncreasingSubsequence.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <vector>

namespace eez::daily {

enum class LisOrder { strict, nondecreasing };
struct LisResult {
    std::vector<std::size_t> indices, ending_length;
};
namespace lis_detail {
template<class Seq, class Less, class Visit>
std::vector<std::size_t> tails(const Seq& a, LisOrder order, Less less, Visit visit) {
    std::vector<std::size_t> t;
    for (std::size_t i=0; i<a.size(); ++i) {
        auto before = [&](auto x, auto y) { return less(a[x],a[y]); };
        auto it = order == LisOrder::strict ? std::lower_bound(t.begin(),t.end(),i,before)
                                            : std::upper_bound(t.begin(),t.end(),i,before);
        auto k = static_cast<std::size_t>(it-t.begin());
        visit(i,k,k ? t[k-1] : a.size());
        if (it == t.end()) t.push_back(i); else *it = i;
    }
    return t;
}
} // namespace lis_detail

template<class Seq, class Less = std::less<>>
std::size_t lis_length(const Seq& a, LisOrder order = LisOrder::strict, Less less = {}) {
    return lis_detail::tails(a,order,less,[](auto,auto,auto){}).size();
}
template<class Seq, class Less = std::less<>>
LisResult longest_increasing_subsequence(const Seq& a, LisOrder order = LisOrder::strict, Less less = {}) {
    LisResult out;
    out.ending_length.resize(a.size());
    std::vector<std::size_t> prev(a.size());
    auto t = lis_detail::tails(a,order,less,[&](auto i, auto k, auto p){
        out.ending_length[i] = k+1;
        prev[i] = p;
    });
    if (!t.empty()) {
        for (auto i=t.back(); i!=a.size(); i=prev[i]) out.indices.push_back(i);
        std::reverse(out.indices.begin(),out.indices.end());
    }
    return out;
}

} // namespace eez::daily
