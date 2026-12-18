#include "../daily/data-structure/LayeredHistogramIndex.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <tuple>
#include <vector>

using eez::daily::LayeredHistogramIndex;
using H = std::uint32_t;
using U = std::uint64_t;
constexpr H top = std::numeric_limits<H>::max();

void verify(LayeredHistogramIndex& ds,const std::vector<H>& a,std::size_t l,std::size_t r,H h) {
    std::optional<std::tuple<std::size_t,std::size_t,H>> best;
    U area = 0, count = 0;
    std::size_t longest = 0, start = l;
    for (auto i = l; i < r; ++i) {
        H low = top;
        for (auto j = i; j < r; ++j) {
            low = std::min(low,a[j]);
            const auto len = j+1-i;
            if (low >= h) {
                ++count;
                if (len > longest) longest = len,start = i;
            }
            const U candidate = U(low)*len;
            const auto witness = std::tuple{i,j+1,low};
            if (candidate && (!best || area < candidate || (area == candidate && witness < *best)))
                area = candidate,best = witness;
        }
    }
    const auto got = ds.at_least(l,r,h);
    assert(got.count == count && bool(got.longest) == bool(longest));
    if (longest) assert(got.longest->l == start && got.longest->r == start+longest);
    const auto rect = ds.largest_rectangle(l,r);
    assert(bool(rect) == bool(best));
    if (rect) {
        assert(rect->area == area);
        assert((std::tuple{rect->l,rect->r,rect->height} == *best));
    }
}

int main() {
    for (unsigned code = 0; code < 729; ++code) {
        std::vector<H> a(6);
        auto m = code;
        for (auto& h : a) h = m%3, m /= 3;
        LayeredHistogramIndex ds(a,{1,2},1+code%7);
        for (std::size_t l = 0; l <= a.size(); ++l)
            for (std::size_t r = l; r <= a.size(); ++r)
                for (H threshold = 0; threshold < 4; ++threshold) verify(ds,a,l,r,threshold);
    }
    const std::vector<H> levels{0,1,3,7,8,10,900,top-2,top};
    std::mt19937 gen(64333889);
    for (unsigned t = 0; t < 510; ++t) {
        const std::size_t n = gen()%80;
        std::vector<H> a(n);
        for (auto& h : a) h = levels[gen()%levels.size()];
        LayeredHistogramIndex ds(a,levels,1+gen()%23);
        for (unsigned i = 0; i < 110; ++i) {
            auto l = gen()%(n+1), r = gen()%(n+1);
            if (l > r) std::swap(l,r);
            if (i%9 == 0) l = 0, r = n;
            H x = levels[gen()%levels.size()],y = levels[gen()%levels.size()];
            if (y < x) std::swap(x,y);
            if (i%4 == 0) ds.clamp(l,r,x,y);
            if (i%4 == 1) ds.chmin(l,r,y), x = 0;
            if (i%4 == 2) ds.chmax(l,r,x), y = top;
            if (i%4 == 3) ds.assign(l,r,x), y = x;
            for (auto j = l; j < r; ++j) a[j] = std::clamp(a[j],x,y);
            if (i%2 == 0) {
                l = gen()%(n+1); r = gen()%(n+1);
                if (l > r) std::swap(l,r);
            }
            verify(ds,a,l,r,i%3 == 0 ? gen()%20 : levels[gen()%levels.size()]);
        }
    }
    LayeredHistogramIndex zero({0,0,0});
    assert(!zero.largest_rectangle(0,3));
    assert(zero.at_least(0,3,0).count == 6);
    try { zero.chmax(0,3,4); assert(false); }
    catch (const std::out_of_range&) {}
    try { (void)zero.at_least(3,4,0); assert(false); }
    catch (const std::out_of_range&) {}

    std::vector<H> levels64;
    for (H k = 1; k <= 64; ++k) levels64.push_back(k);
    LayeredHistogramIndex many_levels(levels64,{},7);
    verify(many_levels,levels64,0,64,33);
    many_levels.clamp(4,60,32,48);
    for (std::size_t i = 4; i < 60; ++i) levels64[i] = std::clamp(levels64[i],H{32},H{48});
    verify(many_levels,levels64,0,64,64);
    std::vector<H> too_many;
    for (H k = 1; k <= 65; ++k) too_many.push_back(k);
    try { (void)LayeredHistogramIndex(too_many); assert(false); }
    catch (const std::invalid_argument&) {}

    const std::size_t n = 155000;
    LayeredHistogramIndex high(std::vector<H>(n,top), {1,2}, 32);
    assert(high.largest_rectangle(0,n)->area == U(top)*n);
    high.chmin(0,n,2);
    high.assign(2000,n-3000,1);
    high.chmax(5000,n-4000,2);
    auto left = high.at_least(0,n,2);
    const auto triangle = [](U p) { return p*(p+1)/2; };
    assert(left.count == triangle(2000)+triangle(n-9000)+triangle(3000));
    assert(left.longest->l == 5000 && left.longest->r == n-4000);
    auto rect = high.largest_rectangle(0,n);
    assert(rect->area == 2*(n-9000));
    assert(rect->l == 5000 && rect->r == n-4000);
}
