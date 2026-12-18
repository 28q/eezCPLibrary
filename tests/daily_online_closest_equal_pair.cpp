#include "../daily/data-structure/OnlineClosestEqualPair.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

using eez::daily::OnlineClosestEqualPair;
using S=std::int64_t;
std::mt19937_64 rng(870941);
int pick(int n) { return static_cast<int>(rng()%n); }

template<class Key>
auto brute(const std::vector<Key>& a,int l,int r) {
    using Hit=typename OnlineClosestEqualPair<Key>::Hit;
    std::optional<Hit> best;
    for(int p=l;p<r;++p) for(int q=p+1;q<r;++q) if(a[p]==a[q]) {
        const int gap=q-p;
        if(!best || std::tie(gap,p,q)<std::tie(best->distance,best->first,best->second))
            best=Hit{gap,p,q};
    }
    return best;
}
void random_model(){
    for(int t=0;t<480;++t) {
        int n=pick(175);
        auto val=[&]() -> S {
            int x=pick(40);
            if(x==0)return std::numeric_limits<S>::min();
            if(x==1)return std::numeric_limits<S>::max();
            if(x<=5)return static_cast<S>(rng());
            return x-20;
        };
        std::vector<S> a(n);
        for(auto& x:a)x=val();
        const std::array<int,7> widths{0,1,2,8,43,400,std::numeric_limits<int>::max()};
        OnlineClosestEqualPair<S> ds(a,widths[t%widths.size()]);
        int salt=0;
        for(int q=0;q<720;++q) {
            if(n && q%2==0) {
                int i=(pick(n)+salt)%n;
                S x=q%5?a[i]:val();
                if(q%3==0) x=val();
                assert(ds.set(i,x)==(a[i]!=x));
                a[i]=x;
            }
            int l=(pick(n+1)+salt)%(n+1),r=pick(n+1);
            if(l>r) std::swap(l,r);
            const auto ans=brute(a,l,r);
            assert(ds.query(l,r)==ans);
            salt=ans?ans->distance:0;
            if(n) {
                int i=pick(n);
                std::optional<int> prev,next;
                for(int j=i-1;j>=0;--j) if(a[j]==a[i]) {prev=j;break;}
                for(int j=i+1;j<n;++j) if(a[j]==a[i]) {next=j;break;}
                assert(ds.previous_equal(i)==prev && ds.next_equal(i)==next && ds.get(i)==a[i]);
            }
        }
    }
}
void exhaustive(){
    for(int c=0;c<2187;++c) {
        std::vector<int> a(7);
        for(int i=0,x=c;i<7;++i,x/=3) a[i]=x%3;
        const OnlineClosestEqualPair<int> ds(a,c%4+1);
        for(int i=0;i<7;++i) for(int k=0;k<3;++k) {
            auto b=a;
            auto tested=ds;
            tested.set(i,k);
            b[i]=k;
            for(int l=0;l<=7;++l) for(int r=l;r<=7;++r)
                assert(tested.query(l,r)==brute(b,l,r));
        }
    }
}
void edges(){
    constexpr int n=220000;
    std::vector<int> a(n);
    std::iota(a.begin(),a.end(),0);
    OnlineClosestEqualPair<int> ds(a);
    assert(!ds.query(0,n));
    assert(ds.set(n-1,0));
    assert((ds.query(0,n)==OnlineClosestEqualPair<int>::Hit{n-1,0,n-1}));
    assert(ds.set(n-2,0));
    assert((ds.query(0,n)==OnlineClosestEqualPair<int>::Hit{1,n-2,n-1}));
    assert(ds.set(n-1,n-1));
    assert((ds.query(0,n)==OnlineClosestEqualPair<int>::Hit{n-2,0,n-2}));
    std::vector<std::string> x{"a","bb","c","ddd","ee","f"};
    auto less=[](const auto& a,const auto& b){return a.size()<b.size();};
    using D=OnlineClosestEqualPair<std::string,decltype(less)>;
    D compare(x,2,less);
    assert(!compare.set(0,"z"));
    assert((compare.query(0,6)==D::Hit{2,0,2}));
    assert(compare.set(4,"xyz") && compare.previous_equal(4)==3);
    assert((compare.query(0,6)==D::Hit{1,3,4}));
    bool bad=false;
    try { (void)compare.next_equal(-1); } catch(const std::out_of_range&) { bad=true; }
    assert(bad);
}
int main(){ random_model(); exhaustive(); edges(); }
