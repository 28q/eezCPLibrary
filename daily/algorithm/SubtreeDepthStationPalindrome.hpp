#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubtreeDepthStationPalindrome.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubtreeDepthStationPalindrome.hpp.html
#include "detail/TransportPreorder.hpp"
#include <bit>

namespace eez::daily {
class SubtreeDepthStationPalindrome {
    struct Level{std::vector<int> entry;std::vector<std::uint64_t> parity{0};};
    std::vector<int> in_,out_;std::vector<Level> levels_;
public:
    SubtreeDepthStationPalindrome(std::span<const int> p,std::span<const int> label){
        using namespace transport_detail;Tree t(p);check(label.size()==p.size());Preorder po(t);in_=std::move(po.first);out_=std::move(po.past);
        for(int v:po.at){check(0<=label[v]&&label[v]<64);auto d=std::size_t(t.depth[v]);if(d==levels_.size())levels_.emplace_back();auto&l=levels_[d];
            l.entry.push_back(in_[v]);l.parity.push_back(l.parity.back()^(std::uint64_t(1)<<label[v]));}}
    bool can(int u,int h)const{
        transport_detail::check(0<=u&&std::size_t(u)<in_.size()&&h>=0);if(std::size_t(h)>=levels_.size())return true;const auto&l=levels_[h];
        auto at=[&](int x){return std::size_t(std::lower_bound(l.entry.begin(),l.entry.end(),x)-l.entry.begin());};
        return std::popcount(l.parity[at(out_[u])]^l.parity[at(in_[u])])<=1;
    }
};
} // namespace eez::daily
