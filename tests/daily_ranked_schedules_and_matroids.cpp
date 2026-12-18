#include "../daily/optimization/KBestIntervalSchedules.hpp"
#include "../daily/optimization/WeightedCompletionSchedule.hpp"
#include "../daily/optimization/WeightedMatroidGreedy.hpp"
#include "../daily/optimization/WeightedParallelUnitJobs.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <set>
#include <tuple>
#include <utility>
#include <vector>

using namespace eez::daily;
using I=std::int64_t;
using U=std::uint64_t;

int main(){
    std::mt19937 rng(7117014);
    for(int z=0;z<800;++z){
        const int n=1+int(rng()%7),m=int(rng()%10);
        std::vector<std::pair<int,int>> edges;
        std::vector<I> w;
        for(int j=0;j<m;++j){edges.emplace_back(rng()%n,rng()%n);w.push_back(I(rng()%19)-9);}
        const auto setup=[&](){
            std::vector<int> which(n);
            std::iota(which.begin(),which.end(),0);
            return [&,which](std::size_t i) mutable {
                auto [a,b]=edges[i];
                if(which[a]==which[b])return false;
                const auto x=which[a],y=which[b];
                for(auto& p:which)if(p==x)p=y;
                return true;
            };
        };
        std::vector<std::optional<I>> best(m+1);
        int rank=0;
        std::vector<unsigned> forests;
        for(unsigned s=0;s<(1U<<m);++s){
            // Acyclic iff each nonempty component of the selected multigraph is a tree.
            std::vector<std::vector<int>> graph(n);
            I value=0;
            for(int i=0;i<m;++i)if(s&(1U<<i)){
                const auto [a,b]=edges[i];
                graph[a].push_back(b);graph[b].push_back(a);value+=w[i];
            }
            std::vector<bool> seen(n);
            bool ok=true;
            for(int r=0;r<n;++r)if(!seen[r]){
                std::vector<int> q{r};seen[r]=true;
                std::size_t deg=0;
                for(std::size_t j=0;j<q.size();++j){
                    deg+=graph[q[j]].size();
                    for(int u:graph[q[j]])if(!seen[u]){seen[u]=true;q.push_back(u);}
                }
                if(deg!=2*(q.size()-1)){ok=false;break;}
            }
            if(!ok)continue;
            const int k=std::popcount(s);
            rank=std::max(rank,k);forests.push_back(s);
            if(!best[k]||value>*best[k])best[k]=value;
        }
        auto got=weighted_matroid_greedy(w,setup(),MatroidGreedyMode::basis,std::nullopt,true);
        I value=0;
        assert(got.selected.size()==std::size_t(rank));
        for(auto i:got.selected)value+=w[i];
        assert(value==best[rank]&&got.trace.size()==std::size_t(m));
        unsigned prefix=0;
        for(auto step:got.trace){
            prefix|=1U<<step.element;
            int want=0;
            for(auto f:forests)if((f&prefix)==f)want=std::max(want,std::popcount(f));
            assert(step.prefix_rank==std::size_t(want));
        }
        const std::size_t k=rng()%(m+2);
        auto t=weighted_matroid_greedy(w,setup(),MatroidGreedyMode::positive_only,k);
        assert(t.attained_requested_rank==(k<=std::size_t(rank)));
        if(t.attained_requested_rank){
            value=0;for(auto i:t.selected)value+=w[i];
            assert(value==best[k]);
        }
        auto optional=weighted_matroid_greedy(w,setup());
        value=0;for(auto i:optional.selected)value+=w[i];
        assert(value==**std::max_element(best.begin(),best.end()));
    }
    for(int z=0;z<1500;++z){
        const auto n=rng()%9,m=rng()%4;
        std::vector<WeightedParallelUnitJob> a;
        for(std::size_t i=0;i<n;++i){
            auto x=I(rng()%8)-4,y=I(rng()%8)-4;
            a.push_back({std::min(x,y),std::max(x,y),I(rng()%21)-7});
        }
        U best=0;
        std::vector<U> load(8);
        const auto rec=[&](auto&& self,std::size_t i,U value)->void{
            if(i==n){best=std::max(best,value);return;}
            self(self,i+1,value);
            if(a[i].weight<=0)return;
            for(I t=a[i].release;t<a[i].deadline;++t)if(load[t+4]<m){
                ++load[t+4];self(self,i+1,value+U(a[i].weight));--load[t+4];
            }
        };
        rec(rec,0,0);
        const auto got=weighted_parallel_unit_jobs(a,m);
        assert(got.weight==best);
        U weight=0;
        std::set<std::pair<I,std::size_t>> slots;
        std::set<std::size_t> used;
        for(auto q:got.jobs){
            assert(q.id<n&&q.machine<m&&used.insert(q.id).second&&slots.emplace(q.start,q.machine).second);
            assert(a[q.id].release<=q.start&&q.start<a[q.id].deadline);
            assert(a[q.id].weight>0);
            weight+=U(a[q.id].weight);
        }
        assert(weight==best);
    }
    for(int z=0;z<1250;++z){
        const unsigned n=rng()%12,k=rng()%40;
        std::vector<RankedScheduleInterval> a;
        for(unsigned j=0;j<n;++j){const I l=I(rng()%15)-7;a.push_back({l,l+1+I(rng()%5),I(rng()%23)-11});}
        std::vector<I> want;
        for(unsigned s=0;s<(1U<<n);++s){
            bool ok=true;I v=0;
            for(unsigned i=0;i<n;++i)if(s&(1U<<i)){
                v+=a[i].weight;
                for(unsigned j=0;j<i;++j)if((s&(1U<<j))&&a[i].start<a[j].end&&a[j].start<a[i].end)ok=false;
            }
            if(ok)want.push_back(v);
        }
        std::sort(want.rbegin(),want.rend());
        const auto got=k_best_interval_schedules(a,k);
        assert(got.size()==std::min(std::size_t(k),want.size()));
        std::set<unsigned> seen;
        for(std::size_t i=0;i<got.size();++i){
            assert(got[i].weight==want[i]);
            unsigned mask=0;I weight=0;
            std::optional<I> end;
            for(auto j:got[i].indices){
                assert(j<n&&!(mask&(1U<<j))&&(!end||a[j].start>=*end));
                mask|=1U<<j;end=a[j].end;weight+=a[j].weight;
            }
            assert(weight==want[i]&&seen.insert(mask).second);
        }
    }
    for(int z=0;z<600;++z){
        const auto n=rng()%8;
        std::vector<WeightedCompletionJob> a;
        for(std::size_t i=0;i<n;++i)a.push_back({I(rng()%20),I(rng()%20)});
        std::vector<std::size_t> p(n);
        std::iota(p.begin(),p.end(),0);
        const auto cost=[&](const auto& order){
            U now=0,weight=0;
            for(auto i:order){now+=a[i].duration;weight+=now*a[i].weight;}
            return weight;
        };
        U best=std::numeric_limits<U>::max();
        do {best=std::min(best,cost(p));}while(std::next_permutation(p.begin(),p.end()));
        const auto got=weighted_completion_schedule(a);
        assert(got.cost==best&&cost(got.order)==best);
        auto ids=got.order;
        std::sort(ids.begin(),ids.end());
        for(std::size_t i=0;i<n;++i)assert(ids[i]==i);
        U now=0;
        for(auto i:got.order){now+=a[i].duration;assert(got.completion[i]==now);}
    }
    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();
    const WeightedParallelUnitJob ext[]{{lo,hi,hi},{lo,lo+1,1},{hi-1,hi,-1}};
    const auto huge=weighted_parallel_unit_jobs(ext,1);
    assert(huge.jobs.size()==2&&huge.weight==U(hi)+1);
    const WeightedCompletionJob tail[]{{hi,0},{hi,0},{1,1}};
    const auto time=weighted_completion_schedule(tail);
    assert(time.cost==1&&time.completion[1]==std::numeric_limits<U>::max());
}
