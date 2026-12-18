#include "../daily/data-structure/DynamicInversionCount.hpp"
#include "../daily/data-structure/EliasFano.hpp"
#include "../daily/data-structure/RegisteredRectangleAddSum.hpp"
#include "../daily/math/ModInt.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <string>
#include <vector>
using namespace eez::daily;
using U=std::uint64_t;
constexpr U mx=std::numeric_limits<U>::max();
std::mt19937_64 rng(42187);
int rnd(int n){return static_cast<int>(rng()%static_cast<unsigned>(n));}
void elias() {
    for(int trial=0;trial<900;++trial) {
        std::vector<U> a(static_cast<std::size_t>(rnd(950)));
        for(auto& x:a) {
            switch(trial%6){
                case 0:x=rng();break;
                case 1:x=rng()%65536;break;
                case 2:x=mx-rng()%65536;break;
                case 3:x=rng()%2 ? U(7) : mx;break;
                case 4:x=(rng()%9000)<<45;break;
                default:x=73;break;
            }
        }
        std::sort(a.begin(),a.end());
        EliasFano f(a);
        for(std::size_t i=0;i<a.size();++i)assert(f.at(i)==a[i]);
        assert(f.unary_high_bits()<=3*a.size()+1);
        for(int i=0;i<160;++i) {
            U x=(!a.empty()&&i%3)?a[rng()%a.size()]:rng();
            auto l=std::lower_bound(a.begin(),a.end(),x),r=std::upper_bound(a.begin(),a.end(),x);
            assert(f.lower_bound(x)==static_cast<std::size_t>(l-a.begin()));
            assert(f.upper_bound(x)==static_cast<std::size_t>(r-a.begin()));
            assert(f.count(x)==static_cast<std::size_t>(r-l));
            assert(f.predecessor(x)==(r==a.begin()?std::optional<U>{}:*(r-1)));
            assert(f.successor(x)==(l==a.end()?std::optional<U>{}:*l));
        }
    }
    EliasFano f({U(0),mx});
    assert(f.at(1)==mx&&f.lower_bound(mx)==1&&f.upper_bound(mx)==2&&f.count(0)==1);
}
void inversions() {
    for(int it=0;it<500;++it) {
        int n=1+rnd(85);
        std::vector<std::string> a(n);
        auto cmp=[it](auto const& x,auto const& y){return (it%2)?x>y:x<y;};
        using I=DynamicInversionCount<std::string,decltype(cmp)>;
        std::vector<typename I::Candidate> choices;
        std::vector<std::vector<std::string>> bucket(n);
        for(int i=0;i<n;++i) {
            a[i]=std::to_string(rnd(21));
            for(int j=0;j<10;++j) {
                auto x=std::to_string(rnd(21));
                bucket[i].push_back(x);choices.emplace_back(i,x);
            }
        }
        I inv(a,choices,cmp);
        for(int j=0;j<140;++j) {
            int i=rnd(n);
            assert(inv.get(i)==a[i]&&!inv.set(i,"invalid"));
            auto x=bucket[i][rnd(10)];
            assert(inv.set(i,x)); a[i]=x;
            std::int64_t count=0,incident=0;
            for(int l=0;l<n;++l)for(int r=l+1;r<n;++r)if(cmp(a[r],a[l])){
                ++count;
                if(i==l||i==r)++incident;
            }
            assert(inv.count()==count&&inv.incident(i)==incident);
        }
    }
    DynamicInversionCount<bool> bits(std::vector<bool>{true,false,false},{{1,true}});
    assert(bits.count()==2 && bits.get(1)==false);
    assert(bits.set(1,true) && bits.count()==2 && bits.get(1)==true);
}
template<class R>
R rect(){int x=rnd(22)-11,y=rnd(22)-11,u=rnd(22)-11,v=rnd(22)-11;if(x>u)std::swap(x,u);if(y>v)std::swap(y,v);return {x,y,u,v};}
void rectangles() {
    using T=long long;
    using D=RegisteredRectangleAddSum<T>;
    using R=D::Rectangle;
    for(int i=0;i<350;++i){
        std::vector<R> choices(1+rnd(60));
        for(auto& r:choices)r=rect<R>();
        D d(choices);
        std::vector a(22,std::vector<T>(22));
        for(int j=0;j<185;++j){
            R c=choices[rnd(static_cast<int>(choices.size()))];
            int x=rnd(71)-35;
            assert(d.add(c,x));
            for(long long i=c.left;i<c.right;++i)
              for(long long j=c.bottom;j<c.top;++j)a[i+11][j+11]+=x;
            assert(!d.add({100,100,101,101},23));
            auto q=rect<R>();
            long long expected=0;
            for(long long i=q.left;i<q.right;++i)
              for(long long j=q.bottom;j<q.top;++j)expected+=a[i+11][j+11];
            assert(d.sum(q)==expected);
        }
    }
    using M=ModInt<998244353>;
    using L=RegisteredRectangleAddSum<M>;
    constexpr auto lo=std::numeric_limits<long long>::min(),hi=std::numeric_limits<long long>::max();
    const L::Rectangle all{lo,lo,hi,hi}, unit{lo,lo,lo+1,lo+1};
    L full({all,unit});
    assert(full.add(all,M(7)));
    assert(full.add(unit,M(-2)));
    M length(mx);
    assert(full.sum(all)==length*length*M(7)-M(2));
    assert(full.sum(unit)==M(5));
    assert(full.sum({hi-1,hi-1,hi,hi})==M(7));
}
int main(){elias();inversions();rectangles();}
