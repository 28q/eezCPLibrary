#include "../daily/dp/MultipleChoiceKnapsack.hpp"
#include "../daily/optimization/KBestAssignments.hpp"
#include "../daily/optimization/ReleasedWeightedCompletion.hpp"
#include "../daily/optimization/WeightedLineKMedian.hpp"
#include <algorithm>
#include <cassert>
#include <bit>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <set>
#include <vector>

using namespace eez::daily;
using I=std::int64_t;
using U=std::uint64_t;

int main() {
    std::mt19937 rng(27151822);
    for(int z=0;z<900;++z){
        const unsigned n=rng()%8;
        std::vector<ReleasedCompletionJob>a;
        for(unsigned i=0;i<n;++i)a.push_back({rng()%15,rng()%9,rng()%15});
        std::vector<unsigned> order(n);
        std::iota(order.begin(),order.end(),0);
        U want=std::numeric_limits<U>::max();
        do{
            U t=0,c=0;
            for(auto i:order){t=std::max(t,a[i].release)+a[i].duration;c+=t*a[i].weight;}
            want=std::min(want,c);
        }while(std::next_permutation(order.begin(),order.end()));
        const auto ans=released_weighted_completion(a);
        assert(ans.cost==want&&ans.order.size()==n);
        U t=0,c=0;std::vector<bool> used(n);
        for(auto i:ans.order){
            assert(i<n&&!used[i]);used[i]=true;
            t=std::max(t,a[i].release)+a[i].duration;c+=t*a[i].weight;
            assert(ans.completion[i]==t);
        }
        assert(c==want);
    }
    for(int z=0;z<1250;++z){
        const unsigned n=rng()%10,k=rng()%11;
        std::vector<WeightedLinePoint> a;
        for(unsigned i=0;i<n;++i)a.push_back({I(rng()%21)-10,I(rng()%7)});
        I want=std::numeric_limits<I>::max();
        if(!n)want=0;
        for(unsigned s=1;s<(1U<<n);++s)if(unsigned(std::popcount(s))<=k){
            I sum=0;
            for(auto p:a){
                I best=1000;
                for(unsigned j=0;j<n;++j)if(s&(1U<<j))best=std::min(best,I(std::llabs(p.position-a[j].position)));
                sum+=best*p.weight;
            }
            want=std::min(want,sum);
        }
        const auto got=weighted_line_k_median(a,k);
        assert(bool(got)==(want!=std::numeric_limits<I>::max()));
        if(!got)continue;
        assert(got->cost==want&&got->centers.size()==std::min(n,k)&&got->cluster.size()==n);
        I sum=0;
        for(unsigned i=0;i<n;++i){
            assert(got->cluster[i]<got->centers.size());
            sum+=a[i].weight*std::llabs(a[i].position-got->centers[got->cluster[i]]);
        }
        assert(sum==want);
    }
    for(int z=0;z<1700;++z){
        const unsigned n=rng()%6,cap=rng()%23;
        std::vector<std::vector<GroupedKnapsackItem>> a(n);
        for(auto& g:a)for(unsigned i=0,m=rng()%5;i<m;++i)g.push_back({rng()%9,I(rng()%27)-13});
        for(const bool exact:{false,true}){
            std::optional<I> want;
            const auto rec=[&](auto&& self,unsigned i,std::size_t w,I score)->void{
                if(w>cap)return;
                if(i==n){
                    if((!exact||w==cap)&&(!want||score>*want))want=score;
                    return;
                }
                for(auto j:a[i])self(self,i+1,w+j.weight,score+j.value);
            };
            rec(rec,0,0,0);
            const auto got=multiple_choice_knapsack(a,cap,exact);
            assert(bool(got)==bool(want));
            if(!got)continue;
            assert(got->item.size()==n&&got->value==want);
            std::size_t load=0;I score=0;
            for(unsigned i=0;i<n;++i){
                assert(got->item[i]<a[i].size());const auto j=a[i][got->item[i]];
                score+=j.value;load+=j.weight;
            }
            assert(load==got->weight&&load<=cap&&(!exact||load==cap)&&score==want);
        }
    }
    for(int z=0;z<900;++z){
        const unsigned n=rng()%7,m=rng()%8,k=rng()%40;
        std::vector<std::vector<std::optional<I>>> a(n,std::vector<std::optional<I>>(m));
        for(auto& row:a)for(auto& x:row)if(rng()%4)x=I(rng()%29)-14;
        std::vector<I>want;
        const auto rec=[&](auto&& self,unsigned i,unsigned used,I score)->void{
            if(i==n){want.push_back(score);return;}
            for(unsigned j=0;j<m;++j)if(!(used&(1U<<j))&&a[i][j])
                self(self,i+1,used|(1U<<j),score+*a[i][j]);
        };
        rec(rec,0,0,0);
        std::sort(want.begin(),want.end());
        const auto got=k_best_assignments(a,k);
        assert(got.size()==std::min<std::size_t>(k,want.size()));
        std::set<std::vector<std::size_t>> seen;
        for(std::size_t i=0;i<got.size();++i){
            auto& p=got[i];
            assert(p.column.size()==n&&p.cost==want[i]&&seen.insert(p.column).second);
            unsigned used=0;I score=0;
            for(unsigned j=0;j<n;++j){
                const auto c=p.column[j];
                assert(c<m&&!(used&(1U<<c))&&a[j][c]);used|=1U<<c;score+=*a[j][c];
            }
            assert(score==want[i]);
        }
    }
    const WeightedLinePoint wide[]{{-1'000'000'000,500'000'000},{1'000'000'000,500'000'000}};
    assert(weighted_line_k_median(wide,1)->cost==1'000'000'000'000'000'000LL);
    assert(weighted_line_k_median(wide,3)->cost==0);
    constexpr U max=std::numeric_limits<U>::max();
    const ReleasedCompletionJob extremes[]{{0,1,max},{max-1,0,0}};
    assert(released_weighted_completion(extremes).cost==max);
    constexpr I lim=(std::numeric_limits<I>::max()/8/3-1)/5;
    const std::vector<std::vector<std::optional<I>>> far{{lim,std::nullopt,-lim},{std::nullopt,lim,-lim}};
    const auto ans=k_best_assignments(far,10);
    assert(ans.size()==3 && ans[0].cost==0 && ans[1].cost==0 && ans[2].cost==2*lim);
}
