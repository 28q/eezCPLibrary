#include "../daily/data-structure/PersistentFoldDeque.hpp"

#include <algorithm>
#include <cstdint>
#include <cassert>
#include <deque>
#include <random>
#include <string>

using eez::daily::PersistentFoldDeque;
int main() {
    auto append=[](const std::string& x,const std::string& y){return x+y;};
    PersistentFoldDeque d(std::string{},append);
    std::vector<std::deque<char>> oracle(1);
    std::mt19937 rng(77219);
    for (int i=0;i<50000;++i) {
        int version=i%3==0?i:int(rng()%oracle.size());
        auto a=oracle[version];
        char x=char('a'+rng()%26);
        unsigned op=rng()%5;
        if(a.empty()) op%=2;
        int v=-1;
        if(op==0) {a.push_front(x);v=d.push_front(version,std::string(1,x));}
        if(op==1) {a.push_back(x);v=d.push_back(version,std::string(1,x));}
        if(op==2) {a.pop_front();v=d.pop_front(version);}
        if(op==3) {a.pop_back();v=d.pop_back(version);}
        if(op==4) {std::reverse(a.begin(),a.end());v=d.reverse(version);}
        assert(v==int(oracle.size()));
        oracle.push_back(a);
        for (int test:{v,version,int(rng()%oracle.size())}) {
            const auto& b=oracle[test];
            assert(d.size(test)==int(b.size()) && d.empty(test)==b.empty());
            assert(d.fold(test)==std::string(b.begin(),b.end()));
            for(int k=0;k<int(b.size());++k) assert(d.at(test,k)==std::string(1,b[k]));
            if (!b.empty()) {
                assert(d.front(test)==std::string(1,b.front()));
                assert(d.back(test)==std::string(1,b.back()));
            }
        }
    }
    auto must_throw=[](auto f) {
        bool rejected=false;
        try { f(); } catch(const std::out_of_range&) {rejected=true;}
        assert(rejected);
    };
    must_throw([&]{d.front(0);});
    must_throw([&]{d.back(0);});
    must_throw([&]{d.pop_front(0);});
    must_throw([&]{d.pop_back(0);});
    must_throw([&]{d.size(-1);});
    must_throw([&]{d.at(1,-1);});
    must_throw([&]{d.at(1,1);});

    {
        using F=std::pair<std::uint64_t,std::uint64_t>;
        const F identity{1,0};
        // Unsigned affine maps compose modulo 2^64, in traversal order.
        auto compose=[](F x,F y) { return F{x.first*y.first,x.second*y.first+y.second}; };
        PersistentFoldDeque affine(identity,compose,100000);
        std::deque<F> flat;
        int v=0;
        for (int j=0;j<100000;++j) {
            F x{rng()|1u,rng()};
            if (j%2) { flat.push_back(x); v=affine.push_back(v,x); }
            else { flat.push_front(x); v=affine.push_front(v,x); }
            if (j%12001==0) {
                const int flipped=affine.reverse(v);
                F a=identity,b=identity;
                for (auto e:flat) { a=compose(a,e); b=compose(e,b); }
                assert(affine.fold(v)==a && affine.fold(flipped)==b);
            }
        }
    }

    // Long chains and opposed branches at an internal LCA.
    auto sum=[](long long a,long long b){return a+b;};
    PersistentFoldDeque deep(0LL,sum,800010);
    int v=0,n=500000;
    for(int i=0;i<n;++i) v=deep.push_back(v,i);
    auto r=deep.reverse(v);
    for(int i=0;i<120000;++i) {
        int j=rng()%n;
        assert(deep.at(v,j)==j && deep.at(r,j)==n-1-j);
    }
    assert(deep.fold(v)==1LL*n*(n-1)/2 && deep.fold(v)==deep.fold(r));
    int z=deep.pop_front(deep.pop_back(v)),m=85000;
    for(int j=1;j<=m;++j) {
        z=deep.push_back(z,n+j);
        z=deep.push_front(z,-j);
    }
    assert(deep.front(z)==-m && deep.back(z)==n+m);
    assert(deep.at(z,m)==1 && deep.at(z,m+n-3)==n-2);
    assert(deep.fold(z)==1LL*n*(n-1)/2-(n-1)+1LL*m*n);
    assert(deep.at(v,n-1)==n-1 && deep.at(r,n-1)==0);
}
