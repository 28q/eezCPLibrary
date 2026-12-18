#include "../daily/data-structure/OnlineIntervalThresholdIndex.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using eez::daily::OnlineIntervalThresholdIndex;
using D=OnlineIntervalThresholdIndex;
using U=std::uint64_t;
std::mt19937_64 rng(813884);
int pick(int n) { return static_cast<int>(rng()%n); }

D::Stats brute(const std::vector<U>& a,int l,int r) {
    D::Stats want;
    if(l<r) want.minimum=a[l];
    for(int i=l;i<r;++i) {
        want.minimum=std::min(want.minimum,a[i]);
        want.maximum=std::max(want.maximum,a[i]);
        want.covered+=(a[i]!=0);
    }
    return want;
}
void random_cases() {
    for(int t=0;t<380;++t) {
        int n=pick(150);
        D ds(n);
        std::vector<U> ref(n);
        std::map<std::pair<int,int>,U> exact;
        U size=0;
        for(int q=0;q<750;++q) {
            int l=pick(n+1),r=pick(n+1);
            if(l>r) std::swap(l,r);
            if(q%5==1 && !exact.empty() && q%2==0) {
                auto it=exact.begin();
                std::advance(it,pick(exact.size()));
                l=it->first.first; r=it->first.second;
            }
            U a=pick(26);
            auto it=exact.find({l,r});
            auto previous=it==exact.end()?0:it->second;
            if(q%5==0) {
                ds.insert(l,r,a);
                if(l<r && a) {
                    exact[{l,r}]+=a;
                    size+=a;
                    for(int i=l;i<r;++i) ref[i]+=a;
                }
            }
            if(q%5==1) {
                if(previous && q%3==0) a=previous;
                bool ok=a<=previous;
                assert(ds.erase(l,r,a)==ok);
                if(ok && a) {
                    if(a==previous) exact.erase(it);
                    else it->second-=a;
                    size-=a;
                    for(int i=l;i<r;++i) ref[i]-=a;
                }
            }
            assert(ds.size()==size);
            assert(ds.all()==brute(ref,0,n));
            it=exact.find({l,r});
            assert(ds.multiplicity(l,r)==(it==exact.end()?0:it->second));
            assert(ds.query(l,r)==brute(ref,l,r));
            U threshold=q%4==0?0:pick(300);
            std::optional<U> below,at_least;
            for(int i=l;i<r;++i) {
                if(ref[i]<threshold && !below) below=i;
                if(ref[i]>=threshold && !at_least) at_least=i;
            }
            assert(ds.first_at_least(l,r,threshold)==at_least);
            assert(ds.first_below(l,r,threshold)==below);
            if(n) {
                int i=pick(n);
                assert(ds.coverage(i)==ref[i]);
            }
            if(q%7==0) {
                U k=0;
                for(int i=0;i<n;++i) if(ref[i]) assert(ds.kth_covered(k++)==U(i));
                assert(!ds.kth_covered(k));
            }
        }
        for(auto [interval,multiplicity]:exact)
            assert(ds.erase(interval.first,interval.second,multiplicity));
        assert(ds.live_nodes()==0 && ds.size()==0 && ds.all()==D::Stats{});
    }
}
void extremes() {
    constexpr U m=std::numeric_limits<U>::max();
    D ds(m);
    ds.insert(0,m,m-2);
    ds.insert(100,300,2);
    assert((ds.all()==D::Stats{m,m-2,m}));
    assert(ds.first_at_least(0,m,m)==100 && ds.first_below(100,m,m)==300);
    assert(ds.coverage(m-1)==m-2 && ds.kth_covered(m-1)==m-1);
    assert((ds.query(100,200)==D::Stats{100,m,m}));
    assert(ds.multiplicity(100,300)==2);
    bool bad=false;
    try { ds.insert(0,1); } catch(const std::overflow_error&) { bad=true; }
    assert(bad && ds.size()==m && ds.coverage(0)==m-2);
    assert(ds.erase(100,300));
    ds.insert(400,402);
    assert(ds.erase(0,m,m-2));
    assert(ds.all().covered==202 && ds.kth_covered(200)==400 && !ds.kth_covered(202));
    assert(ds.first_below(101,301,1)==300 && ds.first_at_least(301,m,1)==400);
    assert(!ds.erase(99,300) && !ds.erase(100,300,2));
    assert(ds.erase(100,300) && ds.erase(400,402));
    assert(ds.allocated_nodes() && !ds.live_nodes());
}
void stress() {
    constexpr U n=400000;
    D ds(n);
    for(U i=0;i<n;i+=2) ds.insert(i,i+1);
    auto arena=ds.allocated_nodes();
    assert(ds.size()==n/2 && ds.kth_covered(100000)==200000 && ds.first_below(100,200,1)==101);
    assert((ds.all()==D::Stats{n/2,0,1}));
    for(U i=0;i<n;i+=2) assert(ds.erase(i,i+1));
    assert(ds.live_nodes()==0 && ds.allocated_nodes()==arena);
    for(U i=0;i<n;i+=2) ds.insert(i,i+1);
    assert(ds.allocated_nodes()==arena && ds.live_nodes()==arena);
}
int main(){random_cases(); extremes(); stress();}
