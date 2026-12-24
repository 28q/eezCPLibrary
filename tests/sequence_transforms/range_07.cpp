#include "daily/algorithm/OrderedPositiveSplitRepair.hpp"
#include "daily/algorithm/IncreasingReplacementPalette.hpp"
#include "daily/algorithm/AbsoluteDistanceSortingCenters.hpp"
#include "daily/algorithm/OneRangeOffsetFrequency.hpp"
#include "daily/algorithm/LeftmostUphillIncrement.hpp"
#include "daily/algorithm/BankComplementSorting.hpp"
#include "daily/algorithm/MirroredDifferenceChanges.hpp"
#include "daily/algorithm/BudgetRadiusPowerFloor.hpp"
#include "daily/algorithm/OriginalStockHeapRetreat.hpp"
#include "daily/algorithm/ParallelDescentErosion.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <queue>
#include <set>
using V=std::vector<int>;
using namespace eez::daily;
auto words(int n,int k){std::vector<V> a(1);for(int i=0;i<n;++i){std::vector<V>b;
    for(const auto& x:a){for(int y=0;y<k;++y){auto z=x;z.push_back(y);b.push_back(z);}}a.swap(b);}return a;}
int main(){int cases=0;
    for(int n=0;n<=4;++n)for(auto p:words(n,3)){for(int&x:p)++x;
        std::set<V> seen{p};std::queue<V> todo;todo.push(p);int opt=-1;
        while(!todo.empty()){auto v=todo.front();todo.pop();if(std::is_sorted(v.begin(),v.end())){opt=int(v.size())-n;break;}
            for(int i=0;i<int(v.size());++i)for(int x=1;x<v[i];++x){auto y=v;y[i]-=x;y.insert(y.begin()+i,x);
                if(seen.insert(y).second)todo.push(y);}}
        auto s=ordered_positive_split_repair(p);assert(s && int(s->moves)==opt);V y;
        for(int i=0;i<n;++i){const auto [x,a,b]=s->blocks[i];assert(a*x+b*(x+1)==p[i]);y.insert(y.end(),a,x);y.insert(y.end(),b,x+1);}
        assert(std::is_sorted(y.begin(),y.end()));++cases;
    }
    for(int n=0;n<=4;++n)for(const auto& p:words(n,4))for(int mask=0;mask<16;++mask){
        V bank;for(int j=0;j<4;++j)if(mask>>j&1)bank.push_back(j);
        int best=n+1;V first;bool feasible=false;
        auto enumerate=[&](auto&& self,int i,V& y,int moves,bool mode)->void{
            if(i==n){if(mode){if(!feasible || y<first){feasible=true;first=y;}}else best=std::min(best,moves);return;}
            V options=bank;if(mode)for(int& x:options)x-=p[i];options.push_back(p[i]);
            for(int x:options)if(i==0 || (mode?y.back()<=x:y.back()<x)){
                y.push_back(x);self(self,i+1,y,moves+(x!=p[i]),mode);y.pop_back();}
        };
        V tmp;enumerate(enumerate,0,tmp,0,false);enumerate(enumerate,0,tmp,0,true);
        auto a=increasing_replacement_palette(p,bank);assert((a?a->moves:n+1)==best);
        if(a){int d=0;for(int i=0;i<n;++i){if(i)assert(a->result[i-1]<a->result[i]);if(p[i]!=a->result[i]){++d;
            assert(std::find(bank.begin(),bank.end(),a->result[i])!=bank.end());}}assert(d==a->moves);}
        auto b=bank_complement_sorting(p,bank);assert(bool(b)==feasible);if(b)assert(V(b->values.begin(),b->values.end())==first);cases+=2;
    }
    for(int n=0;n<=7;++n)for(auto p:words(n,3)){
        for(int&x:p)--x;
        const auto interval=absolute_distance_sorting_centers(p,-5,5);
        for(int c=-5;c<=5;++c){V y=p;for(int&x:y)x=std::abs(x-c);
            assert((interval && interval->first<=c && c<=interval->second)==std::is_sorted(y.begin(),y.end()));++cases;}
        for(int t=-1;t<=1;++t){int mx=0;for(int l=0;l<=n;++l)for(int r=l;r<=n;++r)for(int h=-2;h<=2;++h){
            int v=0;for(int i=0;i<n;++i)v+=p[i]+(l<=i && i<r?h:0)==t;mx=std::max(mx,v);}
            auto s=one_range_offset_frequency(p,t);assert(int(s.frequency)==mx);V y=p;for(auto i=s.left;i<s.right;++i)y[i]+=int(s.offset);
            assert(std::count(y.begin(),y.end(),t)==mx);++cases;}
        V u=p;int steps=0;for(;;){int i=0;while(i+1<n && u[i]>=u[i+1])++i;if(i+1>=n)break;
            ++steps;assert(leftmost_uphill_increment(p,steps)==std::size_t(i));++u[i];++cases;}
        assert(!leftmost_uphill_increment(p,steps+1));
        V ids(n);std::iota(ids.begin(),ids.end(),0);V death(n);int rounds=0;
        for(;;){V keep;for(int j=0;j<int(ids.size());++j){auto i=ids[j];
            if(j && p[i]<p[ids[j-1]])death[i]=rounds+1;else keep.push_back(i);}
            if(ids==keep){break;}++rounds;ids.swap(keep);}
        auto a=parallel_descent_erosion(p);assert(a.rounds==std::size_t(rounds) && V(a.death.begin(),a.death.end())==death);++cases;
    }
    for(int n=0;n<=5;++n){const auto all=words(n,3);for(auto& p:all){
        int opt=n;for(auto& q:all){int d=n?std::abs(q.front()-q.back()):0,c=0;bool yes=true;
            for(int i=0;i<n;++i){c+=p[i]!=q[i];if(i<n/2 && std::abs(q[i]-q[n-1-i])!=d)yes=false;}if(yes)opt=std::min(opt,c);}
        auto a=mirrored_difference_changes(p,2);assert(a && a->moves==opt);
        int c=0;for(int i=0;i<n;++i){assert(a->result[i]>=0 && a->result[i]<=2);c+=a->result[i]!=p[i];
            if(i<n/2)assert(std::abs(a->result[i]-a->result[n-1-i])==a->difference);}assert(c==opt);++cases;
    }}
    for(int n=1;n<=4;++n)for(auto& p:words(n,2))for(auto& cap:words(n,2))for(int r=0;r<n;++r)for(int b=0;b<=n;++b){
        int best=-100;for(auto& x:words(n,2)){bool ok=true;int sum=0;V y=p;for(int i=0;i<n;++i){
            if(x[i]>cap[i]){ok=false;}sum+=x[i];for(int j=0;j<n;++j)if(std::abs(i-j)<=r)y[j]+=x[i];}
            if(ok && sum<=b)best=std::max(best,*std::min_element(y.begin(),y.end()));}
        auto a=budget_radius_power_floor(p,r,cap,b);assert(a && a->floor==best);
        int sum=0;V y=p;for(int i=0;i<n;++i){assert(a->additions[i]<=cap[i]);sum+=a->additions[i];
           for(int j=0;j<n;++j)if(std::abs(i-j)<=r)y[j]+=a->additions[i];}
        assert(sum<=b && *std::min_element(y.begin(),y.end())==best);++cases;
    }
    for(int n=1;n<=6;++n)for(auto p:words(n,4)){for(int& x:p)x*=2;
        int best=-1;auto f=[&](auto&& self,int i,V& v)->void{
            if(i>=n){best=std::max(best,*std::min_element(v.begin(),v.end()));return;}
            for(int k=0;k<=p[i]/3;++k){v[i]-=3*k;v[i-1]+=k;v[i-2]+=2*k;self(self,i+1,v);v[i]+=3*k;v[i-1]-=k;v[i-2]-=2*k;}};
        V y=p;f(f,2,y);auto a=original_stock_heap_retreat(p);assert(a && a->floor==best);
        for(int i=2;i<n;++i){const auto k=a->sends[i];assert(k>=0 && 3*k<=p[i]);y[i]-=3*k;y[i-1]+=k;y[i-2]+=2*k;}
        assert(*std::min_element(y.begin(),y.end())==best);++cases;
    }
    assert(absolute_distance_sorting_centers(V{INT32_MIN,INT32_MAX},INT64_MIN,INT64_MAX)->second==-1);
    assert(!ordered_positive_split_repair(V{0}));assert(!budget_radius_power_floor(V{0},0,V{-1},1));
    assert(!original_stock_heap_retreat(V{-1}));std::cout<<"range 07: "<<cases<<" independent comparisons passed\n";
}
