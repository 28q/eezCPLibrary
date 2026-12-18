#include "../daily/data-structure/OfflineDynamicRangeKth.hpp"
#include "../daily/data-structure/OfflineRangeMex.hpp"
#include "../daily/data-structure/PersistentRankedMultiset.hpp"
#include "../daily/data-structure/ProgressionFenwick.hpp"
#include "../daily/data-structure/SparseAffineRangeSum.hpp"
#include "../daily/math/ModInt.hpp"
#include <algorithm>
#include <cassert>
#include <limits>
#include <map>
#include <numeric>
#include <random>
#include <set>
#include <string>
#include <vector>
using namespace eez::daily;
std::mt19937 rng(9584321);
int rnd(int n){return static_cast<int>(rng()%static_cast<unsigned>(n));}
void mex(){
    for(int run=0;run<620;++run){
        int n=rnd(160);std::vector<long long>a(n);
        int kinds=1+rnd(160);for(auto& x:a)x=rnd(kinds)-rnd(5);
        if(n)a[rnd(n)]=std::numeric_limits<long long>::max();
        if(n>1)a[rnd(n)]=std::numeric_limits<long long>::min();
        std::vector<std::pair<std::size_t,std::size_t>> q;
        std::vector<std::size_t>want;
        for(int i=0;i<150;++i){
            int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);
            std::set<long long> t(a.begin()+l,a.begin()+r);
            long long x=0;while(t.contains(x))++x;
            want.push_back(static_cast<std::size_t>(x));q.emplace_back(l,r);
        }
        assert(offline_range_mex(a,q)==want);
    }
    std::vector<unsigned long long>a{~0ULL,3,0,2,1};
    assert(offline_range_mex(a,std::vector<std::pair<std::size_t,std::size_t>>{{0,5},{1,1},{4,5}})==
           (std::vector<std::size_t>{4,0,0}));
}
void timeline(){
    for(int it=0;it<550;++it){
        int n=1+rnd(95);std::vector<std::string> start(n);
        for(auto& x:start)x=std::to_string(rnd(71)-35);
        auto now=start;auto less=[it](auto const& a,auto const& b){return it%2?a>b:a<b;};
        std::vector<RangeKthOperation<std::string>> ops;
        std::vector<std::string> want;
        for(int j=0;j<200;++j){
            if(rnd(2)){
                auto p=static_cast<std::size_t>(rnd(n));
                auto x=std::to_string(rnd(141)-70);
                ops.emplace_back(RangeKthSet<std::string>{p,x});now[p]=x;
            }else{
                int l=rnd(n),r=l+1+rnd(n-l),k=rnd(r-l);
                ops.emplace_back(RangeKthQuery{static_cast<std::size_t>(l),static_cast<std::size_t>(r),static_cast<std::size_t>(k)});
                std::vector<std::string> seq(now.begin()+l,now.begin()+r);
                std::sort(seq.begin(),seq.end(),less);want.push_back(seq[k]);
            }
        }
        assert(offline_dynamic_range_kth(start,ops,less)==want);
    }
    std::vector<int> a;std::vector<RangeKthOperation<int>> ops;
    assert(offline_dynamic_range_kth(a,ops).empty());
}
template<class T> void progression(){
    for(int it=0;it<300;++it){
        int n=rnd(105);std::vector<T> a(n);ProgressionFenwick<T> f(n);
        for(int j=0;j<220;++j){
            int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);
            if(rnd(3)){
                int u=rnd(900)-450,v=rnd(61)-30;
                f.add(l,r,T(u),T(v));for(int i=l;i<r;++i)a[i]+=T(u+v*(i-l));
            }
            assert(f.sum(l,r)==std::accumulate(a.begin()+l,a.begin()+r,T{}));
            if(n){int i=rnd(n);assert(f.get(i)==a[i]);}
        }
    }
}
void sparse(){
    using M=ModInt<998244353>;using U=std::uint64_t;
    constexpr auto nmax=std::numeric_limits<U>::max();
    SparseAffineRangeSum<M> huge(nmax,2);
    huge.apply(1,nmax-1,3,4);
    assert(huge.sum(0,nmax)==M(nmax-2)*10+4);
    huge.apply(nmax-7,nmax,0,9);
    assert(huge.sum(nmax-8,nmax)==73&&huge.get(nmax-1)==9);
    huge.apply(0,nmax,2,1);
    assert(huge.sum(nmax-8,nmax)==154);
    for(int run=0;run<510;++run){
        int n=rnd(200),x=rnd(155)-75;std::vector<M>a(n,M(x));SparseAffineRangeSum<M> f(n,M(x));
        for(int j=0;j<280;++j){
            int l=rnd(n+1),r=rnd(n+1);if(l>r)std::swap(l,r);
            if(rnd(2)){
                M b=rnd(7),c=rnd(301)-150;
                f.apply(l,r,b,c);
                for(int i=l;i<r;++i)a[i]=b*a[i]+c;
            }
            auto old=f.allocated_nodes();
            assert(f.sum(l,r)==std::accumulate(a.begin()+l,a.begin()+r,M{}));
            assert(f.sum(0,n)==std::accumulate(a.begin(),a.end(),M{}));
            assert(f.allocated_nodes()==old);
        }
    }
}
void ranked(){
    for(int run=0;run<420;++run){
        int n=1+rnd(45);std::vector<std::string> keys;for(int i=0;i<n;++i)keys.push_back(std::to_string(i));
        auto less=[run](const auto& a,const auto& b){return run%2?a>b:a<b;};
        PersistentRankedMultiset mul(keys,less);
        using Map=std::map<std::string,std::uint64_t,decltype(less)>;
        std::vector<Map> versions{Map(less)};
        for(int j=0;j<180;++j){
            auto i=static_cast<std::size_t>(rnd(static_cast<int>(versions.size())));
            auto k=keys[rnd(n)];auto amount=static_cast<std::uint64_t>(rnd(7));auto copy=versions[i];
            if(rnd(2)){
                assert(mul.insert(i,k,amount)==versions.size());
                copy[k]+=amount;versions.push_back(std::move(copy));
            }else{
                auto p=mul.erase(i,k,amount);
                if(copy[k]<amount)assert(!p);
                else{assert(p==versions.size());copy[k]-=amount;versions.push_back(std::move(copy));}
            }
            i=static_cast<std::size_t>(rnd(static_cast<int>(versions.size())));
            const auto& s=versions[i];std::vector<std::string>a;
            for(const auto& [key,w]:s)for(std::uint64_t x=0;x<w;++x)a.push_back(key);
            auto pos=static_cast<std::size_t>(rnd(static_cast<int>(a.size()+1)));
            assert(mul.size(i)==a.size());
            assert(mul.kth(i,pos)==(pos==a.size()?std::optional<std::string>{}:a[pos]));
            auto lower=std::lower_bound(a.begin(),a.end(),k,less),upper=std::upper_bound(a.begin(),a.end(),k,less);
            assert(mul.order_of_key(i,k)==static_cast<std::uint64_t>(lower-a.begin()));
            assert(mul.count(i,k)==static_cast<std::uint64_t>(upper-lower));
        }
    }
    PersistentRankedMultiset t(std::vector<int>{-1,0,2});
    auto mx=std::numeric_limits<std::uint64_t>::max();
    auto v=t.insert(0,2,mx);
    assert(t.kth(v,mx-1)==2);
    bool threw=false;try{(void)t.insert(v,0);}catch(const std::overflow_error&){threw=true;}
    assert(threw&&!t.erase(v,0));auto empty=t.erase(v,2,mx);
    assert(empty&&t.size(*empty)==0&&t.size(v)==mx);
}
int main(){mex();timeline();progression<long long>();progression<ModInt<8>>();sparse();ranked();}
