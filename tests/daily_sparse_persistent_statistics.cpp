#include "../daily/data-structure/HeavyHitters.hpp"
#include "../daily/data-structure/PersistentUnionFind.hpp"
#include "../daily/data-structure/RangeAddGcd.hpp"
#include "../daily/data-structure/RectangleSparseTable.hpp"
#include "../daily/data-structure/SparseSegmentTree.hpp"
#include <algorithm>
#include <cassert>
#include <limits>
#include <map>
#include <numeric>
#include <random>
#include <string>
#include <vector>

using namespace eez::daily;
using X = std::int64_t;
using U = std::uint64_t;
constexpr auto lo = std::numeric_limits<X>::min(), hi = std::numeric_limits<X>::max();
std::mt19937 rng(237921);
int rnd(int n) { return static_cast<int>(rng() % static_cast<unsigned>(n)); }

void persistent_dsu() {
    for (int trial = 0; trial < 350; ++trial) {
        const int n = 1 + rnd(80);
        std::vector<std::vector<int>> states(1, std::vector<int>(n));
        std::iota(states[0].begin(), states[0].end(), 0);
        PersistentUnionFind d(n);
        for (int i = 0; i < 160; ++i) {
            int v = rnd(static_cast<int>(states.size())), x = rnd(n), y = rnd(n);
            auto s = states[v];
            int from = s[x], to = s[y];
            for (auto& r : s) if (r == from) r = to;
            auto next = d.unite(v, x, y);
            assert(next == states.size());
            states.push_back(std::move(s));
            for (int j = 0; j < 5; ++j) {
                v = rnd(static_cast<int>(states.size())); x = rnd(n); y = rnd(n);
                assert(d.same(v, x, y) == (states[v][x] == states[v][y]));
                assert(d.component_size(v, x) == std::count(states[v].begin(), states[v].end(), states[v][x]));
            }
        }
    }
}
void sparse() {
    auto concat = [](const std::string& a, const std::string& b) { return a + b; };
    SparseSegmentTree tree(std::string{},concat);
    std::map<X,std::string> oracle;
    auto coord = []() -> X {
        switch (rnd(4)) { case 0: return lo + rnd(300); case 1: return hi - rnd(300); default: return rnd(1000)-500; }
    };
    for (int i = 0; i < 22000; ++i) {
        X x = coord(), a = coord(), b = coord();
        if (a > b) std::swap(a,b);
        if (rnd(2)) {
            auto s = std::to_string(rnd(60));
            tree.set(x,s);
            oracle[x]=s;
        } else { tree.erase(x); oracle.erase(x); }
        auto run = [&](bool closed) {
            std::string out;
            auto end = closed ? oracle.upper_bound(b) : oracle.lower_bound(b);
            for (auto it = oracle.lower_bound(a); it != end; ++it) out += it->second;
            return out;
        };
        assert(tree.fold(a,b)==run(false) && tree.fold_closed(a,b)==run(true));
    }
    for (const auto& [x,s] : oracle) { assert(tree.get(x)==s); tree.erase(x); }
    assert(tree.live_nodes()==0 && tree.all_fold().empty());
}
void rectangle() {
    auto op = [](int a,int b){return a|b;};
    for(int i=0;i<320;++i){
        int h=1+rnd(25),w=1+rnd(30);
        std::vector a(h,std::vector<int>(w));
        for(auto& row:a)for(auto& v:row)v=1<<rnd(30);
        RectangleSparseTable table(a,op);
        for(int j=0;j<260;++j){
            int y0=rnd(h+1),x0=rnd(w+1),y1=rnd(h+1),x1=rnd(w+1);
            if(y0>y1)std::swap(y0,y1);
            if(x0>x1)std::swap(x0,x1);
            auto out=table.fold(y0,x0,y1,x1);
            if(y0==y1||x0==x1){assert(!out);continue;}
            int expected=0;
            for(int y=y0;y<y1;++y)for(int x=x0;x<x1;++x)expected|=a[y][x];
            assert(out==expected);
        }
    }
    RectangleSparseTable bits(std::vector<std::vector<bool>>{{false,true},{true,true}},
                              [](bool a,bool b){return a&&b;});
    assert(bits.fold(0,0,2,2)==false && bits.fold(0,1,2,2)==true);
}
U mag(X x) { return x<0 ? U(0)-U(x) : U(x); }
void range_gcd() {
    RangeAddGcd extreme({lo,hi,hi,0});
    assert(extreme.gcd(0,4)==1 && extreme.gcd(0,1)==U(1)<<63);
    extreme.add(1,3,lo);
    assert(extreme.get(1)==-1 && extreme.get(2)==-1 && extreme.gcd(0,4)==1);
    extreme.add(0,1,hi);
    assert(extreme.gcd(0,3)==1 && extreme.get(0)==-1);
    for(int i=0;i<390;++i){
        int n=rnd(95);
        std::vector<X>a(n);
        for(auto& v:a)v=rnd(2001)-1000;
        RangeAddGcd g(a);
        for(int j=0;j<200;++j){
            int l=rnd(n+1),r=rnd(n+1);
            if(l>r)std::swap(l,r);
            if(rnd(2)){
                X x=rnd(101)-50;
                g.add(l,r,x);
                for(int k=l;k<r;++k)a[k]+=x;
            }else{
                U expected=0;
                for(int k=l;k<r;++k)expected=std::gcd(expected,mag(a[k]));
                assert(g.gcd(l,r)==expected);
            }
        }
    }
}
void heavy() {
    for(int it=0;it<700;++it){
        std::size_t k=1+rnd(24);
        HeavyHitters<int> s(k), t(k), z(k);
        std::map<int,U> counts;
        U total=0;
        for(int j=0;j<150;++j){
            int x=rnd(45),weight=rnd(600);
            counts[x]+=weight;total+=weight;
            switch(rnd(3)){case 0:s.add(x,weight);break;case 1:t.add(x,weight);break;default:z.add(x,weight);}
        }
        t.merge(z);
        s.merge(t);
        if(it%3==0){
            s.merge(s);total*=2;
            for(auto& [x,w]:counts)w*=2;
        }
        assert(s.total_weight()==total && s.candidates().size()<=k);
        assert(s.additive_error_bound()<=total/(k+1));
        for(int x=0;x<=45;++x){
            auto b=s.bounds(x);assert(b.lower<=counts[x] && counts[x]<=b.upper);
            if(counts[x]>total/(k+1))assert(b.lower>0);
        }
    }
    HeavyHitters<int> edge(1);
    const U mx=std::numeric_limits<U>::max();
    edge.add(5,mx-1);edge.add(7);assert(edge.bounds(5).upper==mx-1&&edge.total_weight()==mx);
    bool threw=false;try{edge.add(5);}catch(const std::overflow_error&){threw=true;}assert(threw);
}
int main() { persistent_dsu(); sparse(); rectangle(); range_gcd(); heavy(); }
