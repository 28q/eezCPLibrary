#include "../fast/string/PrefixLCS.hpp"
#include <cassert>
#include <random>

using F = eez::fast::PrefixLCS;
using Board = std::vector<std::vector<bool>>;

static int exact(const Board& a,int i,int l,int r) {
    std::vector<int> d(r-l+1);
    for (int v = 0; v < i; ++v) {
        int diag = 0;
        for (int c = l; c < r; ++c) {
            const int old = d[c-l+1];
            d[c-l+1] = a[v][c] ? diag+1 : std::max(d[c-l],old);
            diag = old;
        }
    }
    return d.back();
}
static void test(F& f,const Board& a,int i,int l,int r) {
    int k = exact(a,i,l,r);
    assert(f.query(i,l,r) == k);
    auto w = f.witness(i,l,r);
    assert(int(w.size()) == k);
    int prev = -1, col = l-1;
    for (auto [u,v] : w) {
        assert(u > prev && u < i && v > col && v < r && a[u][v]);
        prev = u;col = v;
    }
    for (int target : {0,k,k+1}) {
        auto r0 = f.first_row(l,r,target), c0 = f.first_end(i,l,target);
        int j = 0,c = l;
        while (j <= f.rows() && exact(a,j,l,r) < target) ++j;
        while (c <= f.columns() && exact(a,i,l,c) < target) ++c;
        assert(r0 == (j > f.rows()?std::nullopt:std::optional(j)));
        assert(c0 == (c > f.columns()?std::nullopt:std::optional(c)));
    }
}
template<class E,class Check> static void rejects(Check f) {
    try { f(); } catch (const E&) { return; }
    assert(false);
}
int main() {
    std::mt19937 r(535914);
    for (int t = 0; t < 240; ++t) {
        int n = t%8==0?63+(t/8)%4:int(r()%12);
        F f(n);
        Board g;
        for (int step = 0; step < 100; ++step) {
            if (!g.empty() && (r()%3 == 0 || g.size() == 23)) { f.pop();g.pop_back(); }
            else {
                g.emplace_back(n);
                for (int j = 0; j < n; ++j) g.back()[j] = r()%5 < unsigned(t%6);
                int calls = 0;
                f.append([&](int j){assert(j == calls++);return g.back()[j];});
                assert(calls == n);
            }
            assert(f.rows() == int(g.size()) && f.columns() == n);
            for (int q = 0; q < 4; ++q) {
                int i = int(r()%(g.size()+1)),l = int(r()%(n+1)),rr = int(r()%(n+1));
                if (l > rr) std::swap(l,rr);
                test(f,g,i,l,rr);
            }
        }
    }
    F f(2049);
    const auto diag = [](int j){return j%2==0;};
    for (int i = 0; i < 512; ++i) f.append(diag);
    for (int i = 0; i <= 512; ++i) assert(f.query(i,1,2049) == i);
    for (int i = 0; i < 512; ++i) f.pop();
    assert(f.rows() == 0 && f.query(0,0,2049) == 0);
    f.append([](int j){return j==2048;});
    assert(f.witness(1,0,2049) == (std::vector<std::pair<int,int>>{{0,2048}}));
    const auto probe = f.query(1,0,2049);
    rejects<int>([&]{f.append([](int j){if(j==15)throw 1;return true;});});
    assert(f.rows() == 1 && f.query(1,0,2049) == probe);
    rejects<std::invalid_argument>([]{F bad(-1);});
    rejects<std::out_of_range>([&]{f.query(2,0,1);});
    rejects<std::out_of_range>([&]{f.query(0,1,0);});
    rejects<std::invalid_argument>([&]{f.first_row(0,0,-1);});
    f.pop();
    rejects<std::out_of_range>([&]{f.pop();});
}
