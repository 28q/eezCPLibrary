#include "../daily/algorithm/StockedRangeChminPlan.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <deque>
#include <iostream>
#include <limits>
#include <numeric>
#include <queue>
#include <vector>

using namespace eez::daily;
using V=std::vector<int>;
using S=std::size_t;
using Ar=std::array<int,3>;

struct StateGraph {
    S n;
    int states=1;
    std::vector<V> words;
    std::vector<std::array<V,3>> next;
    StateGraph(S len,bool up): n(len) {
        for(S i=0;i<n;++i)states*=3;
        words.assign(S(states),V(n));next.resize(S(states));
        for(int k=0;k<states;k++) {
            auto& a=words[S(k)];int x=k;
            for(auto& y:a){y=x%3;x/=3;}
            for(int h=0;h<3;++h){
                auto& out=next[S(k)][S(h)];
                for(S l=0;l<n;++l){
                    V b=a;
                    for(S r=l;r<n;++r){
                        b[r]=up?std::max(b[r],h):std::min(b[r],h);
                        int z=0;for(S i=n;i>0;--i)z=3*z+b[i-1];
                        if(z!=k)out.push_back(z);
                    }
                }
                std::sort(out.begin(),out.end());out.erase(std::unique(out.begin(),out.end()),out.end());
            }
        }
    }
    // A state is (current physical array, unspent stock). All nonempty intervals and unused
    // stock copies can be tried next, in any order. No threshold-component/stack assumptions.
    V exact(int start,const Ar& stock) const {
        int inventories=(stock[0]+1)*(stock[1]+1)*(stock[2]+1);
        Ar mul{1,stock[0]+1,(stock[0]+1)*(stock[1]+1)};
        V best(S(states),-1),d(S(states*inventories),-1);std::queue<int>b;
        int st=(inventories-1)*states+start;d[S(st)]=0;b.push(st);
        while(!b.empty()){
            int id=b.front();b.pop();int v=id%states,s=id/states;
            if(best[S(v)]<0)best[S(v)]=d[S(id)];
            for(int h=0;h<3;h++)if(s/mul[S(h)]%(stock[S(h)]+1)>0)for(int z:next[S(v)][S(h)]){
                int dst=(s-mul[S(h)])*states+z;if(d[S(dst)]>=0)continue;
                b.push(dst);d[S(dst)]=d[S(id)]+1;
            }
        }
        return best;
    }
    // Independent unlimited-stock oracle: 0-1 BFS charging ONLY uses of the chosen height.
    V minimum_for_height(int st,int height) const {
        V d(S(states),1000000);std::deque<int>b;d[S(st)]=0;b.push_front(st);
        while(!b.empty()){
            int v=b.front();b.pop_front();for(int h=0;h<3;h++)for(int z:next[S(v)][S(h)]){
                int cost=(h==height);if(d[S(z)]<=d[S(v)]+cost)continue;
                d[S(z)]=d[S(v)]+cost;if(cost)b.push_back(z);else b.push_front(z);
            }
        }
        return d;
    }
};
int main(){
    std::uint64_t pairs=0,witnesses=0,levelchecks=0;
    for(bool up:{false,true})for(S n=0;n<=4;n++){
        StateGraph g(n,up);
        for(int s=0;s<g.states;s++){
            auto& p=g.words[S(s)];std::array<V,3>demand;
            for(int h=0;h<3;h++)demand[S(h)]=g.minimum_for_height(s,h);
            for(int t=0;t<g.states;t++){
                auto& q=g.words[S(t)];
                auto req=up?range_chmax_requirements(p,q):range_chmin_requirements(p,q);
                assert(bool(req)==(demand[0][S(t)]<1000000));if(!req)continue;
                V a=p;Ar counts{};
                for(auto [l,r]:*req){
                    assert(l<r && r<=n);int h=q[l];counts[S(h)]++;
                    for(S i=l;i<r;i++)a[i]=up?std::max(a[i],h):std::min(a[i],h);
                }
                assert(a==q);
                for(S h=0;h<3;h++){assert(counts[h]==demand[h][S(t)]);++levelchecks;}
            }
            for(int stock=0;stock<27;stock++){
                Ar cnt{stock%3,stock/3%3,stock/9}; V tools;for(int d=1;d<=2;d++)for(int h:{2,0,1})if(cnt[S(h)]>=d)tools.push_back(h);
                V best=g.exact(s,cnt);
                for(int t=0;t<g.states;t++){
                    auto& q=g.words[S(t)];
                    auto a=up?stocked_range_chmax_plan(p,q,tools):stocked_range_chmin_plan(p,q,tools);
                    ++pairs;assert(a.reachable()==(best[S(t)]>=0));
                    if(demand[0][S(t)]==1000000){
                        assert(a.status==RangeClampStatus::wrong_direction && a.wrong_index && *a.wrong_index<n);
                        auto i=*a.wrong_index;assert(up ? p[i]>q[i]:p[i]<q[i]);assert(a.levels.empty());
                    } else {
                        assert(!a.wrong_index);Ar rec{};
                        for(auto x:a.levels){
                            S h=S(q[x.target_index]);assert(!rec[h] && x.available==S(cnt[h]));
                            assert(x.required==S(demand[h][S(t)]) && x.required>0);rec[h]=int(x.required);
                        }
                        for(S h=0;h<3;++h)assert(rec[h]==demand[h][S(t)]);
                    }
                    if(best[S(t)]<0){assert(a.steps.empty() && !a.minimum_operations());continue;}
                    assert(*a.minimum_operations()==S(best[S(t)]));++witnesses;V b=p;std::vector<bool> used(tools.size(),false);
                    for(auto [l,r,id]:a.steps){assert(l<r && r<=n && id<tools.size() && !used[id]);used[id]=true;
                        for(S i=l;i<r;i++)b[i]=up?std::max(b[i],tools[id]):std::min(b[i],tools[id]);}
                    assert(b==q);
                }
            }
        }
    }
    using I=std::int64_t;const auto lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();
    std::array<I,3> p{lo,lo,lo},q{hi,0,hi};std::array<I,2> tool{hi,0};
    auto c=stocked_range_chmax_plan(p,q,tool);assert(c.minimum_operations()==std::nullopt);
    std::array<I,3> t2{hi,hi,0};assert(stocked_range_chmax_plan(p,q,t2).minimum_operations()==3);
    auto d=stocked_range_chmin_plan(q,p,std::array<I,1>{lo});assert(d.minimum_operations()==1);
    assert(stocked_range_chmin_plan(q,std::array<I,0>{},tool).status==RangeClampStatus::length_mismatch);
    {
        // Deep nesting: 100000 operations with a total of 10^10 addressed cells. Replay
        // independently by sweeping the minimum of all active segment caps instead of expanding.
        constexpr S n=200000,m=n/2;V a(n,int(n)),b(n),stock(m);std::iota(stock.rbegin(),stock.rend(),1);
        for(S i=0;i<m;i++){b[i]=int(m-i);b[n-1-i]=b[i];}
        auto plan=stocked_range_chmin_plan(a,b,stock);assert(plan.minimum_operations()==m);
        std::vector<std::vector<std::pair<int,S>>> starts(n);std::vector<bool> used(m,false);std::uint64_t span=0;
        for(auto [l,r,id]:plan.steps){
            assert(l<r && r<=n && id<m && !used[id]);used[id]=true;span+=r-l;starts[l].push_back({stock[id],r});
        }
        assert(span==std::uint64_t(m)*(m+1));
        std::priority_queue<std::pair<int,S>,std::vector<std::pair<int,S>>,std::greater<>> live;
        for(S i=0;i<n;i++){for(auto s:starts[i])live.push(s);while(!live.empty() && live.top().second<=i)live.pop();
            assert(!live.empty() && std::min(a[i],live.top().first)==b[i]);}
    }
    std::cout<<pairs<<" stocked-state BFS pairs, "<<witnesses<<" optimal unit-ID replays, "
             <<levelchecks<<" per-height 0-1 BFS checks, 200k nested stress\n";
}
