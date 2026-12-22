#include "../data-structure/DynamicWaveletMatrix.hpp"
#include "../fast/data-structure/HotPivotWaveletMatrix.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <vector>

template<class T,int L>
void compare(std::size_t repetitions){
    using Alt=eez::HotPivotWaveletMatrix<T,L>;
    std::mt19937_64 rng(1957138+L);
    const auto full=[&]()->T{
        if constexpr(L==64)return T(rng());
        else return T(rng()&((std::uint64_t(1)<<L)-1));
    };
    std::size_t queries=0,edits=0;
    for(std::size_t t=0;t<repetitions;++t){
        constexpr int bits=std::min(L,std::numeric_limits<T>::digits);
        const T largest=T(std::numeric_limits<T>::max()>>(std::numeric_limits<T>::digits-bits));
        const T p=t%3==0?T(0):t%3==1?full():largest;
        std::vector<T> a(t==0?13000:std::size_t(5+rng()%600));
        for(auto& x:a)x=t%5&&rng()%9<7?p:full();
        Alt h;
        if(t%2)h.build(a,p);
        else h.build(a);
        const eez::DynamicWaveletMatrix<T,L> saved(a);
        auto old=saved;
        if(t%2)assert(h.pivot()==p);
        if(t%2&&a.size()>64&&std::count(a.begin(),a.end(),p)>int(a.size()/3))
            assert(h.cold_size()==int(a.size())-std::count(a.begin(),a.end(),p));
        for(int z=0;z<710;++z){
            const int n=int(a.size()),kind=int(rng()%11);
            if(z%97==0){h.prepare_queries();h.prepare_quad_queries();}
            if(!n||kind<2){
                const int i=int(rng()%(n+1));const T x=rng()%2?p:full();
                a.insert(a.begin()+i,x);h.insert(i,x);old.insert(i,x);++edits;
            }else if(kind<4){
                const int i=int(rng()%n);const T x=a[i];
                assert(h.erase(i)==x&&old.erase(i)==x);a.erase(a.begin()+i);++edits;
            }else if(kind<7){
                const int i=int(rng()%n);const T x=rng()%3?p:full();
                assert(h.set(i,x)==a[i]&&old.set(i,x)==a[i]);a[i]=x;++edits;
            }else{
                int l=int(rng()%(n+1)),r=int(rng()%(n+1));
                if(l>r)std::swap(l,r);
                const auto i=int(rng()%n);
                T x=z%4?p:full();
                if constexpr(std::is_signed_v<T>)if(z%7==0)x=-1;
                const T y=full(),lower=std::min(x,y),upper=std::max(x,y);
                const int less=int(std::count_if(a.begin()+l,a.begin()+r,[&](T v){return v<x;}));
                const int eq=int(std::count(a.begin()+l,a.begin()+r,x));
                const auto q=h.rank_all(l,r,x);
                assert(q.less==less&&q.equal==eq&&q.greater==r-l-less-eq);
                assert(h.rank(x,l,r)==eq&&h.range_freq(l,r,x)==less);
                assert(h.rank(x,r)==std::count(a.begin(),a.begin()+r,x));
                assert(h.count_less_pair(l,r,lower,upper)==old.count_less_pair(l,r,lower,upper));
                assert(h.range_freq(l,r,lower,upper)==old.range_freq(l,r,lower,upper));
                const auto e=h.neighbors(l,r,x);
                const auto want=old.neighbors(l,r,x);
                assert(e.previous==want.previous&&e.next==want.next);
                assert(h.prev_value(l,r,x)==want.previous&&h.next_value(l,r,x)==want.next);
                assert(h.access(i)==a[i]&&h.get(i)==a[i]&&h[i]==a[i]);
                std::vector<int> ids;for(int b=0;b<23;++b)ids.push_back(b%3==0?i:int(rng()%n));
                assert(h.access_many(ids)==old.access_many(ids));
                if(l!=r){
                    const int k=int(rng()%(r-l));const auto t=h.kth_smallest_with_count(l,r,k);
                    std::vector<T> b(a.begin()+l,a.begin()+r);std::sort(b.begin(),b.end());
                    assert(t.value==b[k]&&t.less==std::lower_bound(b.begin(),b.end(),b[k])-b.begin());
                    assert(t.equal==std::count(b.begin(),b.end(),b[k]));
                    assert(h.kth_smallest(l,r,k)==b[k]&&h.kth_largest(l,r,k)==b[r-l-1-k]);
                }
                ++queries;
            }
        }
        auto copied=h;
        auto moved=std::move(copied);
        assert(moved.size()==int(a.size()));
        for(int i=0;i<int(a.size());++i)assert(moved[i]==a[i]);
        copied.clear(); copied.push_back(T(0)); assert(copied.pop_back()==T(0));
    }
    std::cout<<L<<" bit "<<queries<<" ranked/access/frequency/neighbor checks and "<<edits<<" edits\n";
}
void large_transitions(){
    using U=std::uint64_t;
    constexpr U peak=1ULL<<63;
    std::vector<U> a(19000);
    for(int i=0;i<int(a.size());++i)a[i]=i%5?peak:i%2?0:UINT64_MAX;
    eez::HotPivotWaveletMatrix<U,64> h(a,peak);
    constexpr std::array<U,3> candidates{0,peak,UINT64_MAX};
    std::mt19937 rng(444127);
    for(int z=0;z<8700;++z){
        const int n=int(a.size());
        const int p=z%4==0?0:z%4==1?n-1:z%4==2?n/2:int(rng()%unsigned(n));
        const U x=candidates[rng()%candidates.size()];
        if(z%17==0){h.insert(p,x);a.insert(a.begin()+p,x);}
        else if(z%17==1){assert(h.erase(p)==a[p]);a.erase(a.begin()+p);}
        else{assert(h.set(p,x)==a[p]);a[p]=x;}
        if(z%199==0){h.prepare_quad_queries();h.prepare_queries();}
        if(z%41==0){
            assert(h.size()==int(a.size()));
            assert(h.cold_size()==int(a.size())-std::count(a.begin(),a.end(),peak));
            std::vector<int> ids;
            for(int i=0;i<27;++i)ids.push_back(int(rng()%a.size()));
            const auto got=h.access_many(ids);
            for(std::size_t i=0;i<ids.size();++i)assert(got[i]==a[ids[i]]);
            const int l=std::min(ids[0],ids[1]),r=std::max(ids[0],ids[1])+1;
            const int low=int(std::count(a.begin()+l,a.begin()+r,0));
            const int same=int(std::count(a.begin()+l,a.begin()+r,peak));
            const auto q=h.rank_all(l,r,peak);
            assert(q.less==low&&q.equal==same&&q.greater==r-l-low-same);
            if(low)assert(h.kth_smallest(l,r,low-1)==0);
            if(same)assert(h.kth_smallest(l,r,low)==peak&&h.kth_smallest(l,r,low+same-1)==peak);
            if(low+same<r-l)assert(h.kth_smallest(l,r,low+same)==UINT64_MAX);
        }
    }
}

void edge_contract(){
    using H=eez::HotPivotWaveletMatrix<int,3>;
    constexpr std::array<int,3> values{0,4,7};
    for(int n=1,patterns=3;n<=4;++n,patterns*=3){
        for(int mask=0;mask<patterns;++mask){
            int z=mask;
            std::vector<int> a(n);
            for(auto& x:a){x=values[z%3];z/=3;}
            for(int i=0;i<n;++i)for(int x:values){
                H h(a,4);h.prepare_quad_queries();
                auto b=a;b[i]=x;
                assert(h.set(i,x)==a[i]&&h.set(i,x)==x);
                assert(h.pivot()==4);
                const auto low=h.rank_all(0,n,-1),high=h.rank_all(0,n,8);
                assert(low.less==0&&low.equal==0&&low.greater==n);
                assert(high.less==n&&high.equal==0&&high.greater==0);
                assert(!h.prev_value(0,n,-1)&&h.next_value(0,n,-1)==*std::min_element(b.begin(),b.end()));
                assert(h.prev_value(0,n,8)==*std::max_element(b.begin(),b.end())&&!h.next_value(0,n,8));
                for(int j=n;j-->0;)assert(h.pop_back()==b[j]);
                assert(h.empty()&&h.pivot()==4&&!h.rank(4,0));
                h.push_back(7);h.push_back(0);assert(h.kth_smallest(0,2,0)==0);
                h.build(std::vector<int>{2,6});assert(!h.pivot()&&h.get(1)==6);
            }
        }
    }
}

void retune_contract(){
    using H=eez::HotPivotWaveletMatrix<int,3>;
    for(int n=0,patterns=1;n<=7;++n,patterns*=3){
        for(int mask=0;mask<patterns;++mask){
            int z=mask;
            std::vector<int> a(n),positions(n);
            std::array<int,3> count{};
            for(int i=0;i<n;++i){a[i]=z%3;z/=3;positions[i]=i;++count[a[i]];}
            std::optional<int> expect;
            int freq=n/4;
            for(int x=0;x<3;++x)if(count[x]>freq){expect=x;freq=count[x];}
            for(int forced:{-1,0,2,7}){
                H h;
                if(forced<0)h.build(a);else h.build(a,forced);
                if(mask%3==0)h.prepare_quad_queries();
                const auto before=h.pivot();
                assert(h.retune_pivot()==(before!=expect));
                assert(h.pivot()==expect&&h.access_many(positions)==a);
                assert(!h.retune_pivot()&&h.access_many(positions)==a);
                const int before_cold=n-(expect?freq:0);
                assert(h.cold_size()==before_cold);
                h.push_back(7);assert(h.pop_back()==7);
            }
        }
    }
    using U=std::uint64_t;
    eez::HotPivotWaveletMatrix<U,64> wide(std::vector<U>{UINT64_MAX,0,UINT64_MAX,0},UINT64_MAX);
    assert(wide.retune_pivot()&&wide.pivot()==0&&wide.rank(UINT64_MAX,4)==2);
    assert(!wide.retune_pivot());
    while(!wide.empty())wide.pop_back();
    assert(wide.retune_pivot()&&!wide.pivot()&&!wide.retune_pivot());
    wide.push_back(UINT64_MAX);assert(wide.retune_pivot()&&wide.pivot()==UINT64_MAX);
    eez::HotPivotWaveletMatrix<U,64> drift(std::vector<U>(16384,0),0);
    for(int i=0;i<drift.size();++i)assert(drift.set(i,UINT64_MAX)==0);
    assert(drift.retune_pivot()&&drift.pivot()==UINT64_MAX&&!drift.cold_size());
    for(int i=0;i<drift.size();++i)assert(drift.set(i,U(i))==UINT64_MAX);
    assert(drift.retune_pivot()&&!drift.pivot()&&drift.cold_size()==drift.size());
    for(int i=0;i<drift.size();++i)assert(drift[i]==U(i));

    // Hide a majority at every position the sampled constructor inspects.
    std::vector<U> hidden(2112,17);
    for(int i=0;i<128;++i)hidden[std::size_t(i)*(hidden.size()-1)/127]=U(500+i);
    eez::HotPivotWaveletMatrix<U,64> missed(hidden);
    assert(!missed.pivot()&&missed.retune_pivot()&&missed.pivot()==17);
    assert(!missed.retune_pivot()&&missed.rank(17,missed.size())==1984);
    for(int i=0;i<missed.size();++i)assert(missed[i]==hidden[i]);

    // Exactly 1/4 does not qualify, including an explicitly supplied value.
    std::vector<int> equal(4096);
    for(int i=0;i<int(equal.size());++i)equal[i]=i%4;
    H quarter(equal,3);quarter.prepare_quad_queries();
    assert(quarter.retune_pivot()&&!quarter.pivot());
    assert(!quarter.retune_pivot()&&quarter.rank(3,4096)==1024);
}

int main(){
    using H=eez::HotPivotWaveletMatrix<std::uint64_t,64>;
    using U=std::uint64_t;
    H g;
    g.build({},UINT64_MAX);assert(g.empty()&&g.pivot()==UINT64_MAX);
    g.push_back(UINT64_MAX);g.push_back(0);g.push_back(UINT64_MAX);
    assert(g.cold_size()==1 && g.kth_smallest(0,3,1)==UINT64_MAX);
    assert(g.set(1,UINT64_MAX)==0&&g.cold_size()==0);
    const std::vector<U> big(135000,42);
    g.build(big);
    assert(g.pivot()==42&&g.cold_size()==0&&g.rank(42,g.size())==g.size());
    for(int i=1;i<1000;i+=7){assert(g.set(i,U(i))==42);}
    g.prepare_quad_queries();
    assert(g.cold_size()==143); // i = 1,8,...,995.
    for(int i=1;i<1000;i+=7){assert(g.set(i,42)==U(i));}
    assert(g.cold_size()==0&&g.rank(42,g.size())==g.size());
    std::vector<U> dispersed(12000);
    for(std::size_t i=0;i<dispersed.size();++i)dispersed[i]=U(17*i);
    g.build(dispersed);assert(!g.pivot()&&g.cold_size()==g.size());
    const auto q=g.kth_smallest_with_count(1,100,31);assert(q.value==32*17&&q.less==31&&q.equal==1);
    try{eez::HotPivotWaveletMatrix<int,3> a({},8);(void)a;assert(false);}
    catch(const std::invalid_argument&){}
    retune_contract();
    edge_contract();
    large_transitions();
    compare<int,7>(27);
    compare<std::uint64_t,64>(34);
    compare<std::uint16_t,16>(7);
    compare<std::uint8_t,64>(5);
}
