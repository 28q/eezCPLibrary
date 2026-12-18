#include "../daily/data-structure/DynamicWeightedQuantile.hpp"
#include <cassert>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <random>
#include <utility>
#include <vector>

using D=eez::daily::DynamicWeightedQuantile;
using U=std::uint64_t;
using S=std::int64_t;
constexpr U u_max=std::numeric_limits<U>::max();
constexpr S lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();
std::mt19937_64 rng(149903);
int pick(int n) { return static_cast<int>(rng()%n); }

D::Cost add(D::Cost a,D::Cost b) {
    D::Cost c{a.hi+b.hi,a.lo+b.lo};
    c.hi+=c.lo<b.lo;
    return c;
}
D::Cost slow_product(U size,U weight) {
    D::Cost out{},cur{0,size};
    while (weight) {
        if (weight%2) out=add(out,cur);
        cur=add(cur,cur);
        weight/=2;
    }
    return out;
}
U position(S x) {
    return x<0?static_cast<U>(x-lo):static_cast<U>(x)+(U{1}<<63);
}
D::Cost brute_cost(const std::map<S,U>& ref,S x) {
    D::Cost sum;
    for(auto [value,w]:ref) {
        const auto a=position(value),b=position(x);
        sum=add(sum,slow_product(a<b?b-a:a-b,w));
    }
    return sum;
}
std::optional<S> select(const std::map<S,U>& a,U k) {
    for (const auto& [x,w]:a) {
        if (k<w) return x;
        k-=w;
    }
    return std::nullopt;
}
void trials() {
    for(int t=0;t<400;++t) {
        D ds;
        std::map<S,U> ref;
        U total=0;
        auto key=[&]() -> S {
            int x=pick(25);
            if (x==0) return lo;
            if (x==1) return hi;
            if (x<5) return static_cast<S>(rng());
            return x-12;
        };
        for(int q=0;q<850;++q) {
            auto x=key();
            U old=ref.contains(x)?ref.at(x):0;
            U w=q%21==0?u_max-rng()%50:q%9==0?U{1}<<pick(64):1+pick(200);
            const bool erase=q%3==0,set=q%3==1;
            if(q%29==0) w=0;
            if (erase) {
                const bool ok=w<=old;
                assert(ds.erase_weight(x,w)==ok);
                if(ok) {
                    if(w==old) ref.erase(x); else ref[x]-=w;
                    total-=w;
                }
            } else {
                const bool fits=set?w<=u_max-(total-old):w<=u_max-total;
                bool success=true;
                try {
                    if(set) ds.set_weight(x,w); else ds.add_weight(x,w);
                } catch(const std::overflow_error&) { success=false; }
                assert(success==fits);
                if(fits) {
                    if (set) {
                        if(w) ref[x]=w; else ref.erase(x);
                        total=total-old+w;
                    } else if (w) { ref[x]+=w; total+=w; }
                }
            }
            U before=0,through=0;
            const S value=key();
            for(auto [k,v]:ref) { if(k<value) before+=v; if(k<=value) through+=v; }
            assert(ds.total_weight()==total && ds.weight_below(value)==before && ds.weight_at_most(value)==through);
            auto it=ref.find(x);
            assert(ds.weight(x)==(it==ref.end()?0:it->second));
            assert(ds.absolute_cost(value)==brute_cost(ref,value));
            const auto k=total?rng()%total:0;
            assert(ds.kth(k)==select(ref,k) && ds.kth(total)==std::nullopt);
            const auto median=ds.median_interval();
            if(!total) assert(!median && ds.minimum_cost()==D::Cost{});
            else {
                const auto a=*select(ref,(total-1)/2),b=*select(ref,total/2);
                assert((median==std::pair{a,b}));
                assert(ds.absolute_cost(a)==ds.absolute_cost(b) && ds.minimum_cost()==brute_cost(ref,a));
            }
        }
    }
}
void edges() {
    D d;
    d.add_weight(lo,u_max);
    auto value=d.absolute_cost(hi);
    assert((value==D::Cost{u_max-1,1}));
    assert(value.decimal()=="340282366920938463426481119284349108225");
    assert(d.kth(u_max-1)==lo && !d.kth(u_max));
    try { d.add_weight(hi); assert(false); } catch(const std::overflow_error&) {}
    assert(d.erase_weight(lo,u_max));
    d.set_weight(lo,u_max/2);
    d.set_weight(hi,u_max/2);
    assert((d.median_interval()==std::pair{lo,hi}));
    assert(d.absolute_cost(lo)==d.absolute_cost(0) && d.absolute_cost(hi)==d.minimum_cost());
    assert(d.minimum_cost()==slow_product(u_max,u_max/2));
    d.set_weight(lo,0);
    assert(d.minimum_cost().decimal()=="0" && d.kth(0)==hi);

    D stress;
    for (S i=-120000;i<120000;++i) stress.add_weight(i,2);
    assert((stress.median_interval()==std::pair<S,S>{-1,0}));
    assert(stress.minimum_cost().lo==U{2}*120000*120000 && stress.minimum_cost().hi==0);
    for (S i=-120000;i<0;++i) assert(stress.erase_weight(i,2));
    assert((stress.median_interval()==std::pair<S,S>{59999,60000}));
}
void published_samples() {
    // ABC127 F: constant terms do not affect the median.
    D d;
    d.add_weight(4);
    assert(d.median_interval()->first==4 && static_cast<S>(d.minimum_cost().lo)+2==2);
    d.add_weight(1);
    assert(d.median_interval()->first==1 && static_cast<S>(d.minimum_cost().lo)+2-8==-3);
    D e;
    e.add_weight(-1000000000,3);
    assert(e.median_interval()->first==-1000000000 && e.minimum_cost().lo+U{3000000000}==U{3000000000});
}
int main(){ trials(); edges(); published_samples(); }
