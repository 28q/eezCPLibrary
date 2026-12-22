#include "../fast/geometry/OrthogonalWindingIndex.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

using I = eez::fast::OrthogonalWindingIndex;
using P = I::Point;
using Ring = std::vector<P>;
using Rings = std::vector<Ring>;

static Ring box(std::int64_t l, std::int64_t b, std::int64_t r, std::int64_t t, bool ccw = true) {
    Ring v{{l,b},{r,b},{r,t},{l,t}};
    if (!ccw) std::reverse(v.begin(),v.end());
    return v;
}
// Oracle does not sweep or use a crossing rule: sum signed turning angles around q.
// This oracle is used only for small integer coordinates.
static std::optional<std::int64_t> angle(const Rings& walks, P q) {
    long double sum = 0;
    for (const auto& w : walks) if (!w.empty()) {
        P prev = w.back();
        for (P next : w) {
            const auto x = prev.x-q.x, y = prev.y-q.y, u = next.x-q.x, v = next.y-q.y;
            const auto cross = x*v-y*u, dot = x*u+y*v;
            if (!cross && dot <= 0) return {};
            sum += std::atan2(static_cast<long double>(cross),static_cast<long double>(dot));
            prev = next;
        }
    }
    return std::llround(sum / (2*std::acos(-1.0L)));
}
static void check(const Rings& walks) {
    const I index(walks);
    for (int x = -7; x <= 7; ++x) for (int y = -7; y <= 7; ++y) {
        P q{x,y};
        auto want = angle(walks,q);
        assert(want == index.query(q));
        assert(index.locate(q,I::Fill::nonzero) == (!want ? I::Location::boundary :
               *want ? I::Location::inside : I::Location::outside));
        assert(index.locate(q,I::Fill::even_odd) == (!want ? I::Location::boundary :
               *want % 2 ? I::Location::inside : I::Location::outside));
    }
}

int main() {
    check({}); check({{},{{0,1}},{{2,2},{2,5}},{{0,-4},{2,-4},{4,-4}}});
    check({box(-5,-5,5,5),box(-3,-3,3,3),box(-1,-1,1,1,false)});
    check({box(-5,-4,0,3),box(0,-2,3,5,false),box(-5,-4,0,3,false)});
    check({{{-3,-3},{0,-3},{0,3},{3,3},{3,0},{-3,0}}}); // crossing
    bool threw = false;
    try { I bad(Rings{{{0,0},{1,1},{0,0}}}); }
    catch (const std::invalid_argument&) { threw = true; }
    assert(threw);
    std::mt19937 gen(159759);
    auto coord = [&]() { return int(gen()%11)-5; };
    for (int t = 0; t < 220; ++t) {
        Rings walks;
        const int w = 1+int(gen()%5);
        for (int i = 0; i < w; ++i) {
            P p{coord(),coord()};
            Ring r{p};
            const int n = int(gen()%18);
            for (int j = 0; j < n; ++j) {
                if (gen()&1) p.x = coord(); else p.y = coord();
                r.push_back(p);
            }
            r.push_back({r[0].x,p.y});
            if (gen()&1) r.push_back(r.front());
            walks.push_back(r);
            if (gen()%6==0) { std::reverse(r.begin(),r.end()); walks.push_back(r); }
        }
        check(walks);
    }
    const auto lo = std::numeric_limits<std::int64_t>::min();
    const auto hi = std::numeric_limits<std::int64_t>::max();
    I extreme(Rings{box(lo,lo,hi,hi),box(-3,-2,2,2,false)});
    assert(!extreme.query({lo,hi}) && !extreme.query({hi,lo+1}));
    assert(extreme.query({lo+1,hi-1})==1 && extreme.query({0,0})==0);
    Rings many;
    for (int i = 1; i <= 20000; ++i) many.push_back(box(-2*i,-2*i,2*i,2*i));
    const I nested(many);
    assert(nested.query({0,0}) == 20000);
    for (int i = 1; i <= 20000; ++i) {
        assert(!nested.query({2*i,-2*i}));
        assert(nested.query({0,2*i-1}) == 20001-i);
    }
}
