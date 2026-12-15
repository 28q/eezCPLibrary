#include "../fast/linear-algebra/CongruenceSystem.hpp"
#include <cassert>
#include <climits>
#include <numeric>
#include <random>
#include <set>

using I = long long;
using Wide = __int128_t;
using V = std::vector<I>;
using Matrix = std::vector<V>;
using System = eez::fast::CongruenceSystem;
static I mod(Wide x,I m) { I a = x%m; return a < 0 ? a+m : a; }
static V product(const Matrix& a,const V& x,I m) {
    V out(a.size());
    for (std::size_t i = 0; i < a.size(); ++i)
        for (std::size_t j = 0; j < x.size(); ++j)
            out[i] = mod(out[i]+Wide(a[i][j])*x[j],m);
    return out;
}
static void outcome(const Matrix& a,const V& b,int n,I m,const System::Outcome& z) {
    if (z.feasible) {
        assert(int(z.solution.size()) == n && z.obstruction.empty());
        V expect = b;
        for (I& v : expect) v = mod(v,m);
        assert(product(a,z.solution,m) == expect);
    } else {
        assert(z.solution.empty() && z.obstruction.size() == b.size());
        I val = 0;
        for (std::size_t i = 0; i < b.size(); ++i) val = mod(val+Wide(z.obstruction[i])*b[i],m);
        assert(val);
        for (int j = 0; j < n; ++j) {
            I z0 = 0;
            for (std::size_t i = 0; i < b.size(); ++i) z0 = mod(z0+Wide(z.obstruction[i])*a[i][j],m);
            assert(!z0);
        }
    }
}
static I determinant(const Matrix& a,I m) {
    const int n = int(a.size());
    std::vector<int> p(n);
    std::iota(p.begin(),p.end(),0);
    I ans = 0;
    do {
        int sign = 1;
        I z = 1%m;
        for (int i = 0; i < n; ++i) {
            z = mod(Wide(z)*a[i][p[i]],m);
            for (int j = i+1; j < n; ++j) if (p[i] > p[j]) sign = -sign;
        }
        ans = mod(ans+Wide(sign)*z,m);
    } while (std::next_permutation(p.begin(),p.end()));
    return ans;
}
template<class E,class F> static void rejects(F f) {
    try { f(); } catch (const E&) { return; }
    assert(false);
}
int main() {
    std::mt19937 r(47826);
    for (int t = 0; t < 670; ++t) {
        const int n = int(r()%4), h = int(r()%5);
        const I m = 1+r()%8;
        Matrix a(h,V(n));
        for (auto& row : a) for (I& v : row) v = int(r()%23)-11;
        System s(n,m,a);
        if (n == h) assert(s.determinant() == determinant(a,m));
        std::set<V> null, images;
        int count = 1;
        for (int i = 0; i < n; ++i) count *= int(m);
        for (int p = 0; p < count; ++p) {
            int state = p;
            V x(n);
            for (I& v : x) {v = state%m; state /= int(m);}
            auto y = product(a,x,m);
            if (y == V(h)) null.insert(x);
            images.insert(y);
        }
        const auto g = s.kernel();
        std::set<V> span;
        auto add = [&](auto&& self,std::size_t i,V x)->void {
            if (i == g.size()) { assert(span.insert(x).second); return; }
            assert(int(g[i].direction.size()) == n && g[i].order > 1);
            for (I z = 0; z < g[i].order; ++z) {
                self(self,i+1,x);
                for (int j = 0; j < n; ++j) x[j] = mod(x[j]+g[i].direction[j],m);
            }
        };
        add(add,0,V(n));
        assert(span == null && s.kernel_size_mod(LLONG_MAX) == I(span.size()));
        assert(s.kernel_size_mod(1) == 0 && s.kernel_size_mod(13) == I(span.size()%13));
        for (int i = 0; i < 14; ++i) {
            V b(h);
            for (I& v : b) v = int(r()%31)-15;
            auto z = s.solve(b);
            outcome(a,b,n,m,z);
            for (I& v : b) v = mod(v,m);
            assert(z.feasible == images.contains(b));
        }
    }
    for (I m : {I(INT_MAX),I(INT_MAX)+1,LLONG_MAX,LLONG_MAX-1}) {
        Matrix a{{LLONG_MIN,LLONG_MAX},{LLONG_MAX-1,LLONG_MIN+3}};
        System d(2,m,a);
        assert(d.determinant() == determinant(a,m));
        for (auto b : {V{LLONG_MIN,LLONG_MAX},V{1,-1},V{0,0}})
            outcome(a,b,2,m,d.solve(b));
        for (const auto& g : d.kernel()) {
            assert(product(a,g.direction,m) == V(2));
            I q = m;
            for (I v : g.direction) q = std::gcd(q,v);
            assert(g.order == m/q);
        }
    }
    System free(3,LLONG_MAX,{});
    assert(free.solve({}).feasible && free.kernel().size() == 3);
    assert(free.kernel_size_mod(LLONG_MAX-1) == 1);
    rejects<std::invalid_argument>([]{System(1,0,{});});
    rejects<std::invalid_argument>([]{System(-1,1,{});});
    rejects<std::invalid_argument>([]{System(2,7,{{1}});});
    rejects<std::invalid_argument>([&]{free.solve({0});});
    rejects<std::invalid_argument>([&]{free.kernel_size_mod(0);});
    rejects<std::invalid_argument>([&]{free.determinant();});
}
