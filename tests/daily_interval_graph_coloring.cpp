#include "../daily/graph/IntervalGraphColoring.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>
using namespace eez::daily;

int main() {
    std::mt19937 rng(97531);
    auto draw=[&](unsigned n){return static_cast<int>(rng()%n);};
    for(int it=0;it<4200;++it) {
        const int n=draw(10);
        std::vector<ColorInterval> intervals;
        for(int i=0;i<n;++i) {
            const int l=draw(23)-11,r=l+draw(8);
            intervals.push_back({l,r});
        }
        for(auto mode:{IntervalOverlap::HalfOpen,IntervalOverlap::Closed}) {
            const bool closed=mode==IntervalOverlap::Closed;
            auto overlap=[&](int i,int j) {
                const auto [a,b]=intervals.at(i);const auto [c,d]=intervals.at(j);
                return closed?std::max(a,c)<=std::min(b,d):std::max(a,c)<std::min(b,d);
            };
            int opt=0;
            for(unsigned s=0;s<1U<<n;++s) {
                bool clique=true;
                for(int i=0;i<n;++i) if(s>>i&1U) for(int j=0;j<i;++j)
                    if((s>>j&1U) && !overlap(i,j)) clique=false;
                if(clique) opt=std::max(opt,std::popcount(s));
            }
            const auto x=color_interval_graph(intervals,mode);
            assert(x.color_count==static_cast<std::size_t>(opt) && x.clique.size()==x.color_count &&
                   x.color.size()==static_cast<std::size_t>(n));
            for(int i=0;i<n;++i) {
                assert(x.color[i]<x.color_count);
                for(int j=0;j<i;++j) if(overlap(i,j)) assert(x.color[i]!=x.color[j]);
            }
            for(std::size_t i=0;i<x.clique.size();++i) {
                for(std::size_t j=0;j<i;++j) assert(x.clique[i]!=x.clique[j] && overlap(x.clique[i],x.clique[j]));
                if(x.overlap_point) {
                    const auto [l,r]=intervals.at(x.clique[i]);
                    assert(l<=*x.overlap_point && (closed?*x.overlap_point<=r:*x.overlap_point<r));
                }
            }
        }
    }
    constexpr auto lo=std::numeric_limits<std::int64_t>::min(),hi=std::numeric_limits<std::int64_t>::max();
    const std::vector<ColorInterval> extremes{ {lo,0}, {0,hi}, {hi,hi}, {0,0} };
    assert(color_interval_graph(extremes).color_count==1);
    assert(color_interval_graph(extremes,IntervalOverlap::Closed).color_count==3);
    const std::vector<ColorInterval> empty{ {lo,lo}, {hi,hi} };
    const auto x=color_interval_graph(empty);
    assert(x.color_count==1 && !x.overlap_point && x.clique==std::vector<std::size_t>{0});
    std::vector<ColorInterval> all(170000,{lo,hi});
    assert(color_interval_graph(all).clique.size()==all.size());
    try { const std::vector<ColorInterval> reversed{{1,0}};(void)color_interval_graph(reversed);assert(false); }
    catch(const std::invalid_argument&) {}
}
