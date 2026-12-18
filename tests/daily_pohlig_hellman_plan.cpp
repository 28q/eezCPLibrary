#include "../daily/math/PohligHellmanPlan.hpp"
#include <array>
#include <cassert>
#include <numeric>
#include <random>
#include <string>

using eez::daily::PohligHellmanPlan;
using U=std::uint64_t;

auto factor(U n) {
    std::vector<std::pair<U,unsigned>> f;
    for(U p=2;p<=n;++p) if(n%p==0) {
        unsigned e=0;
        do {n/=p; ++e;} while(n%p==0);
        f.emplace_back(p,e);
    }
    std::reverse(f.begin(),f.end());
    return f;
}

int main() {
    std::size_t cases=0;
    for(U n=1;n<=90;++n) for(U g=0;g<n;++g) {
        auto add=[n](U a,U b){return (a+b)%n;};
        std::vector<std::optional<U>> brute(n);
        U k=0;
        for(U a=0;!brute[a];a=add(a,g)) brute[a]=k++;
        PohligHellmanPlan plan(g,U{0},add,factor(k),n%5+1);
        assert(plan.order()==k);
        for(U a=0;a<n;++a) { assert(plan.log(a)==brute[a]); ++cases; }
    }
    assert(cases==247065);
    // Full-width smooth order: an additive group with exactly known answers.
    U three20=1;
    for(int i=0;i<20;++i) three20*=3;
    const U n=(U{1}<<32)*three20;
    auto add=[n](U a,U b){return a>=n-b ? a-(n-b) : a+b;};
    PohligHellmanPlan wide(U{1},U{0},add,{{3,20},{2,32}},1);
    std::mt19937_64 rng(4685782);
    for(int i=0;i<1600;++i) {
        U x=rng()%n;
        assert(wide.log(x)==x);
    }
    for(U x:{U{0},U{1},U{1}<<63,n-1}) assert(wide.log(x)==x);
    auto times=[](U a,U b){return a*b%1009;};
    for(U g=1;g<=80;++g) {
        std::array<std::optional<U>,1009> brute{};
        U k=0;
        for(U a=1;!brute[a];a=times(a,g)) brute[a]=k++;
        PohligHellmanPlan plan(g,U{1},times,factor(k),3);
        for(U a=1;a<1009;++a) assert(plan.log(a)==brute[a]);
    }
    using P=std::array<unsigned,3>;
    auto compose=[](P a,P b) { return P{a[b[0]],a[b[1]],a[b[2]]}; };
    const P identity{0,1,2},g{1,2,0};
    PohligHellmanPlan perm(g,identity,compose,{{3,1}});
    assert(perm.log(P{2,0,1})==2&&perm.log(identity)==0&&!perm.log(P{1,0,2}));
    auto custom=[](P a,P b){return a>b;};
    PohligHellmanPlan custom_order(g,identity,compose,{{3,1}},2,custom);
    assert(custom_order.log(g)==1&&!custom_order.log(P{1,0,2}));
    try { (void)PohligHellmanPlan(U{1},U{0},add,{{2,1}}); assert(false); }
    catch(const std::invalid_argument&) {}
    try { (void)PohligHellmanPlan(U{0},U{0},add,{{2,1}}); assert(false); }
    catch(const std::invalid_argument&) {}
    try { (void)PohligHellmanPlan(U{1},U{0},add,{{2,64}}); assert(false); }
    catch(const std::overflow_error&) {}
}
