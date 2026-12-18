#include "../daily/data-structure/OnlineRangeDistinctProfile.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

using eez::daily::OnlineRangeDistinctProfile;
using S=std::int64_t;
std::mt19937_64 rng(270897);
int pick(int n) { return static_cast<int>(rng()%n); }

template<class T>
auto brute(const std::vector<T>& a,int l,int r) {
    std::map<T,int> counts;
    for (int i=l;i<r;++i) ++counts[a[i]];
    int single=0;
    for(auto [key,n]:counts) single+=n==1;
    const auto n=static_cast<int>(counts.size());
    return typename OnlineRangeDistinctProfile<T>::Stats{n,single,n-single};
}
void random_model() {
    for(int t=0;t<460;++t) {
        const int n=pick(210);
        std::vector<S> a(n);
        auto val=[&]() -> S {
            int x=pick(25);
            if(x==0) return std::numeric_limits<S>::min();
            if(x==1) return std::numeric_limits<S>::max();
            if(x<=4) return static_cast<S>(rng());
            return x-15;
        };
        for(auto& v:a) v=val();
        const std::array<int,7> widths{0,1,2,9,41,400,std::numeric_limits<int>::max()};
        OnlineRangeDistinctProfile<S> ds(a,widths[t%widths.size()]);
        int previous=0;
        for(int q=0;q<790;++q) {
            if(n && q%2==0) {
                int i=(pick(n)+previous)%n;
                auto x=q%6==0?a[i]:val();
                assert(ds.set(i,x)==(a[i]!=x));
                assert(ds.get(i)==x);
                a[i]=x;
            }
            int l=(pick(n+1)+previous)%(n+1),r=pick(n+1);
            if(r<l) std::swap(l,r);
            const auto ref=brute(a,l,r);
            assert(ds.query(l,r)==ref && ds.distinct(l,r)==ref.distinct);
            previous=ref.singletons;
        }
    }
}
void exhaustive() {
    for(int c=0;c<729;++c) {
        std::vector<int> a(6);
        for(int i=0,x=c;i<6;++i,x/=3) a[i]=x%3;
        const OnlineRangeDistinctProfile<int> start(a,c%5+1);
        for(int i=0;i<6;++i) for(int k=0;k<3;++k) {
            auto ds=start;
            auto x=a;
            ds.set(i,k);
            x[i]=k;
            for(int l=0;l<=6;++l) for(int r=l;r<=6;++r)
                assert(ds.query(l,r)==brute(x,l,r));
        }
    }
}
void limits() {
    using D=OnlineRangeDistinctProfile<int>;
    constexpr int n=220000;
    std::vector<int> a(n);
    std::iota(a.begin(),a.end(),0);
    D ds(a);
    assert((ds.query(0,n)==D::Stats{n,n,0}));
    for(int i=2;i<n;i+=2) ds.set(i,0);
    assert((ds.query(0,n)==D::Stats{n/2+1,n/2,1}));
    assert((ds.query(n-3,n)==D::Stats{3,3,0}));
    for(int i=0;i<n;i+=2) ds.set(i,i);
    assert((ds.query(0,n)==D::Stats{n,n,0}));
    const std::vector<std::string> labels{"a","ab","x","zzz","yy","abc"};
    auto compare=[](const auto& a,const auto& b){return a.size()<b.size();};
    using C=OnlineRangeDistinctProfile<std::string,decltype(compare)>;
    C eq(labels,1,compare);
    assert((eq.query(0,6)==C::Stats{3,0,3}));
    assert(!eq.set(0,"z") && eq.set(0,"zz"));
    assert((eq.query(0,6)==C::Stats{3,1,2}));
    bool bad=false;
    try { (void)eq.query(-1,3); } catch(const std::out_of_range&) { bad=true; }
    assert(bad);
}
int main(){ random_model(); exhaustive(); limits(); }
