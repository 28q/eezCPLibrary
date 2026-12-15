#include "../fast/optimization/ConvexCostFlow.hpp"
#include <cassert>
#include <random>

using namespace eez::fast::convex_flow;
using I=long long;
using Z=__int128_t;

template<class Cost>
std::optional<Z> brute(const std::vector<I>& supply,const std::vector<Arc>& edges,Cost cost) {
    std::optional<Z> best;
    std::vector<I> net(supply.size());
    auto enumerate=[&](auto&& self,int i,Z value)->void {
        if(i==static_cast<int>(edges.size())) {
            if(net==supply && (!best || value<*best))best=value;
            return;
        }
        const auto [u,v,lo,hi]=edges[i];
        for(I x=lo;x<=hi;++x) {
            net[u]+=x;net[v]-=x;
            self(self,i+1,value+cost(i,x));
            net[u]-=x;net[v]+=x;
        }
    };
    enumerate(enumerate,0,0);
    return best;
}

template<class Cost>
void validate(const std::vector<I>& supply,const std::vector<Arc>& edges,
              Cost cost,const Solution& answer) {
    assert(answer.flow.size()==edges.size());
    std::vector<Z> net(supply.size());
    Z sum=0;
    for(int i=0;i<static_cast<int>(edges.size());++i) {
        const auto [u,v,lo,hi]=edges[i];
        const I x=answer.flow[i];
        assert(lo<=x && x<=hi);
        net[u]+=x;net[v]-=x;
        sum+=cost(i,x);
    }
    assert(sum==answer.cost);
    for(int i=0;i<static_cast<int>(supply.size());++i)assert(net[i]==supply[i]);
}

int main() {
    const auto zero=[](int,I){return 0;};
    assert(solve({}, {}, zero)->cost==0);
    assert(!solve({1,0}, {}, zero));
    assert(!solve({1,-1}, {}, zero));
    assert(!solve({2,-2}, {{0,1,0,1}}, zero));

    constexpr I hi=std::numeric_limits<I>::max(), lo=std::numeric_limits<I>::min();
    const auto negative=[](int,I x){return -x;};
    auto loop=solve({0},{{0,0,0,hi}},negative);
    assert(loop && loop->cost==-Z(hi) && loop->flow==std::vector<I>{hi});

    const std::vector<I> big{hi/2,-hi/2};
    const std::vector<Arc> par{{0,1,0,hi},{0,1,0,hi}};
    const auto extremal=[&](int i,I x){return i?-x:lo+x;};
    auto ext=solve(big,par,extremal);
    assert(ext && ext->cost==Z(lo)-hi/2 && ext->flow==std::vector<I>({0,hi/2}));
    validate(big,par,extremal,*ext);

    // Width and slope both near the signed limit, with only two levels.
    const auto jump=[](int i,I x){return (x==0)==(i==0) ? lo : hi;};
    const std::vector<Arc> one_step{{0,1,0,1},{0,1,0,1}};
    auto huge_difference=solve({1,-1},one_step,jump);
    assert(huge_difference && huge_difference->cost==Z(lo)*2);

    std::mt19937 rng(816289);
    for(int t=0;t<2800;++t) {
        const int n=1+rng()%5,m=rng()%8;
        std::vector<I> supply(n);
        std::vector<Arc> edges;
        std::vector<std::vector<I>> table;
        for(int i=0;i<m;++i) {
            int u=rng()%n,v=rng()%n;
            I low=rng()%3, high=low+rng()%5;
            edges.push_back({u,v,low,high});
            I xv=low+rng()%(high-low+1);
            supply[u]+=xv;supply[v]-=xv;
            I value=int(rng()%41)-20, step=int(rng()%51)-25;
            table.emplace_back(high-low+1);
            for(I x=low;x<=high;++x) {
                table.back()[x-low]=value;
                value+=step;
                step+=rng()%11;
            }
        }
        if(t%4==0 && n>1) {
            int u=rng()%n,v=(u+1)%n;
            supply[u]+=3;supply[v]-=3;
        }
        if(t%23==0)++supply[0];
        const auto costs=[&](int id,I x)->I {
            assert(0<=id && id<m && edges[id].lower<=x && x<=edges[id].upper);
            return table[id][x-edges[id].lower];
        };
        const auto expected=brute(supply,edges,costs);
        const auto got=solve(supply,edges,costs);
        assert(got.has_value()==expected.has_value());
        if(got) {
            assert(got->cost==*expected);
            validate(supply,edges,costs,*got);
        }
    }

    try { solve({0},{{0,0,-1,1}},zero); assert(false); }
    catch(const std::invalid_argument&) {}
    try { solve({0},{{0,0,2,1}},zero); assert(false); }
    catch(const std::invalid_argument&) {}
    try { solve({0},{{0,1,0,1}},zero); assert(false); }
    catch(const std::out_of_range&) {}
    try { solve({hi,-hi},{{0,1,0,hi}},zero); assert(false); }
    catch(const std::overflow_error&) {}
    try { solve({0},{{0,0,hi,hi},{0,0,1,1}},zero); assert(false); }
    catch(const std::overflow_error&) {}
}
