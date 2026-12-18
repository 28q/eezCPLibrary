#include "../daily/data-structure/RegisteredRectanglePaint.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <utility>
#include <vector>

using eez::daily::RegisteredRectanglePaint;
using C = std::int64_t;
using U = std::uint64_t;
using P = std::pair<C,C>;

int main() {
    std::mt19937 gen(4376395);
    for (unsigned t = 0; t < 650; ++t) {
        const unsigned n = 1+gen()%19,m = 1+gen()%23;
        std::vector<C> xs(n+1,-100),ys(m+1,-100);
        for (unsigned i = 0; i < n; ++i) xs[i+1] = xs[i]+1+gen()%9;
        for (unsigned i = 0; i < m; ++i) ys[i+1] = ys[i]+1+gen()%11;
        auto x = xs,y = ys;
        std::reverse(x.begin(),x.end());
        x.insert(x.end(),xs.begin(),xs.end());
        RegisteredRectanglePaint paint(x,y);
        std::vector<std::vector<bool>> state(n,std::vector<bool>(m,false));
        unsigned a,b,l,r;
        const auto pick = [&] {
            a = gen()%(n+1); b = gen()%(n+1); l = gen()%(m+1); r = gen()%(m+1);
            if (a > b) std::swap(a,b);
            if (l > r) std::swap(l,r);
            return RegisteredRectanglePaint::Rect{xs[a],xs[b],ys[l],ys[r]};
        };
        for (int i = 0; i < 125; ++i) {
            auto rect = pick();
            if (i%7 == 0) { a = l = 0; b = n; r = m; rect = {xs[0],xs[n],ys[0],ys[m]}; }
            if (i%3 == 1) paint.flip(rect);
            else paint.paint(rect,i%3 == 0);
            for (auto j = a; j < b; ++j) for (auto k = l; k < r; ++k)
                state[j][k] = i%3 == 1 ? !state[j][k] : i%3 == 0;
            rect = pick();
            U area = 0;
            std::optional<P> first;
            for (auto j = a; j < b; ++j) for (auto k = l; k < r; ++k) if (state[j][k]) {
                area += (xs[j+1]-xs[j])*(ys[k+1]-ys[k]);
                if (!first) first = P{xs[j],ys[k]};
            }
            const auto got = paint.painted_area(rect);
            assert(got.high == 0 && got.low == area && got.decimal() == std::to_string(area));
            assert(paint.first_painted(rect) == first);
            auto j = gen()%n,k = gen()%m;
            assert(paint.get(xs[j+1]-1,ys[k+1]-1) == state[j][k]);
            assert(!paint.get(xs.back(),ys.front()));
        }
    }

    constexpr C lo = std::numeric_limits<C>::min(),hi = std::numeric_limits<C>::max();
    constexpr U top = std::numeric_limits<U>::max(),half = U{1}<<63;
    RegisteredRectanglePaint full({lo,0,hi},{lo,hi});
    full.flip({lo,hi,lo,hi});
    const auto entire = full.painted_area({lo,hi,lo,hi});
    assert(entire.high == top-1 && entire.low == 1);
    assert(entire.decimal() == "340282366920938463426481119284349108225");
    full.paint({0,hi,lo,hi},false);
    auto left = full.painted_area({lo,hi,lo,hi});
    assert(left.high == half-1 && left.low == half);
    assert(full.first_painted({lo,hi,lo,hi}) == P(lo,lo));
    assert(full.get(-1,-1) && !full.get(0,hi));
    full.flip({lo,hi,lo,hi});
    assert(full.first_painted({lo,hi,lo,hi}) == P(0,lo));
    assert((full.painted_area({lo,hi,lo,hi}) == RegisteredRectanglePaint::Area{half-2,half+1}));
    full.paint({lo,hi,lo,hi},false);
    assert(full.painted_area({lo,hi,lo,hi}).decimal() == "0");

    try { full.flip({-1,0,lo,hi}); assert(false); }
    catch (const std::out_of_range&) {}
    try { (void)full.painted_area({hi,lo,lo,hi}); assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)RegisteredRectanglePaint({1,1},{0,1}); assert(false); }
    catch (const std::invalid_argument&) {}

    std::vector<C> many;
    for (C i = 0; i <= 50000; ++i) many.push_back(100*i);
    RegisteredRectanglePaint skinny({0,1,3,7},many);
    skinny.paint({0,7,0,5000000},true);
    skinny.flip({1,3,1500000,4000000});
    assert(skinny.painted_area({0,7,0,5000000}).low == 30000000);
    assert(skinny.first_painted({1,3,1500000,5000000}) == P(1,4000000));
}
