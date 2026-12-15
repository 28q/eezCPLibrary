#include "../fast/data-structure/LazyRectangle.hpp"
#include <cassert>
#include <limits>
#include <random>

using S = std::int64_t;
struct Sum {
    using value_type = S;
    struct action_type { S a,b; };
    S identity() const { return 0; }
    S combine(S a,S b) const { return a+b; }
    S apply(action_type f,S sum,int n) const { return f.a*sum+f.b*n; }
    action_type compose(action_type f,action_type g) const { return {f.a*g.a,f.a*g.b+f.b}; }
};
using D = eez::fast::LazyRectangle<Sum>;

int main() {
    std::mt19937 rng(81878);
    for (int it = 0; it < 360; ++it) {
        const auto gen = [&]{return S(rng()%13)-6;};
        const int n = int(rng()%35);
        std::vector<D::Point> p;
        for (int i = 0; i < n; ++i) p.push_back({gen(),gen(),gen()});
        std::vector<bool> live(n,true);
        D d(p,Sum{});
        for (int q = 0; q < 320; ++q) {
            unsigned k = rng()%7;
            if (p.empty() && k < 4) k = 0;
            if (!k) {
                int id = int(p.size());
                p.push_back({gen(),gen(),gen()});
                live.push_back(true);
                assert(d.append(p.back().x,p.back().y,p.back().value) == id);
            } else if (k < 4) {
                unsigned id = rng()%p.size();
                bool was = live[id];
                if (k == 1) {
                    assert(d.erase(int(id)) == was);
                    live[id] = false;
                } else if (k == 2) {
                    S x = gen();
                    assert(d.set(int(id),x) == was);
                    if (was) p[id].value = x;
                } else if (was) assert(d.get(int(id)) == p[id].value);
                else assert(!d.get(int(id)));
            } else {
                S xl = gen(),yl = gen(),xr = gen(),yr = gen();
                if (q%5 != 0) {
                    if (xl > xr) std::swap(xl,xr);
                    if (yl > yr) std::swap(yl,yr);
                }
                if (q%7 == 0) { xl = yl = -100; xr = yr = 100; }
                Sum::action_type f{S(rng()%3)-1,gen()};
                S z = 0;
                if (k == 4) d.apply(xl,yl,xr,yr,f);
                for (std::size_t i = 0; i < p.size(); ++i) if (live[i]) {
                    auto& g = p[i];
                    if (xl <= g.x && g.x <= xr && yl <= g.y && g.y <= yr) {
                        if (k == 4) g.value = f.a*g.value+f.b;
                        else z += g.value;
                    }
                }
                if (k > 4) assert(d.fold(xl,yl,xr,yr) == z);
            }
            assert(d.size() == std::count(live.begin(),live.end(),true));
        }
    }
    {
        constexpr S lo = std::numeric_limits<S>::min(), hi = std::numeric_limits<S>::max();
        D d({{lo,hi,1},{lo,hi,2},{hi,lo,3}},Sum{});
        d.apply(lo,lo,hi,hi,{2,3});
        d.apply(lo,lo,hi,hi,{3,2});
        assert(d.fold(lo,hi,lo,hi) == 40);
        assert(d.erase(0) && !d.erase(0) && !d.set(0,8) && !d.get(0));
        for (int i = 0; i < 4095; ++i) assert(d.append(lo,hi,1) == i+3);
        d.apply(lo,lo,hi,hi,{-1,4});
        const int id = d.append(lo,hi,100);
        assert(d.get(id) == 100 && d.get(id-1) == 3);
        assert(d.get(1) == -19 && d.get(2) == -25 && !d.get(0));
        assert(d.fold(lo,hi,lo,hi) == 4095*3+100-19);
        bool invalid = false;
        try { (void)d.get(id+1); } catch (const std::out_of_range&) { invalid = true; }
        assert(invalid);
    }
    D empty({},Sum{});
    empty.apply(0,0,0,0,{2,4});
    assert(empty.fold(0,0,0,0) == 0 && empty.size() == 0);
    assert(empty.append(0,0,17) == 0 && empty.get(0) == 17);
}
