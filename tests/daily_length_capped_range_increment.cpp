#include "../daily/algorithm/LengthCappedRangeIncrement.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <queue>
#include <vector>

using namespace eez::daily;
using I=std::int64_t;using U=std::uint64_t;using Z=std::size_t;
using Caps=std::vector<Z>;using Values=std::vector<I>;
static constexpr U umax=std::numeric_limits<U>::max();
static void checked_add(U& a,U b){assert(b<=umax-a);a+=b;}
static void replay(const Values& p,const Values& q,const Caps& b,const UnitRangeAdditionPlan& a){
    const Z n=p.size();std::vector<U> begin(n+1),finish(n+1);
    assert(a.batches.size()<=n);UnitRangeAdditionCount total;
    for(auto [l,r,delta,times]:a.batches){
        assert(delta==1 && l<r && r<=b.at(l) && r<=n && times);
        checked_add(begin[l],times);checked_add(finish[r],times);
        total.lo+=times;total.hi+=total.lo<times;
    }
    assert(total==a.count);
    U live=0;
    for(Z i=0;i<n;++i){
        assert(finish[i]<=live);live-=finish[i];checked_add(live,begin[i]);
        assert(p[i]<=q[i] && static_cast<U>(q[i])-static_cast<U>(p[i])==live);
    }
    assert(finish[n]==live);
}
static std::size_t count_checks=0;
static void check_small(const Caps& b,int k=-1){
    const int n=static_cast<int>(b.size());std::vector<int> pow3(n+1,1);
    for(int i=0;i<n;++i)pow3[i+1]=3*pow3[i];
    std::vector<int> dist(pow3[n],-1),fifo{0};dist[0]=0;
    // A state consists of all cell heights. Enumerate each legal nonempty interval
    // literally, stopping when one of its cells already has height 2.
    for(Z head=0;head<fifo.size();++head){
        const int x=fifo[head];
        for(int l=0;l<n;++l){int y=x;
            for(int r=l;r<static_cast<int>(b[l]);++r){
                if(x/pow3[r]%3==2)break;
                y+=pow3[r];
                if(dist[y]<0){dist[y]=dist[x]+1;fifo.push_back(y);}
            }
        }
    }
    Values p(n),q(n);
    for(int i=0;i<n;++i)p[i]=i%4-2;
    for(int s=0;s<pow3[n];++s){
        for(int i=0;i<n;++i)q[i]=p[i]+s/pow3[i]%3;
        auto rc=right_capped_range_increment_count(p,q,b); auto rp=right_capped_range_increment_plan(p,q,b);
        auto compare=[&](const auto& c,const auto& plan){
            ++count_checks; assert(bool(c)==(dist[s]>=0) && bool(plan)==bool(c));
            if(!c)return;
            const UnitRangeAdditionCount e{0,static_cast<U>(dist[s])};
            assert(*c==e && plan->count==e);replay(p,q,b,*plan);
        };
        compare(rc,rp);
        if(k>=0)compare(length_capped_range_increment_count(p,q,k),length_capped_range_increment_plan(p,q,k));
    }
}
static void caps(Caps& b,Z i){
    if(i==b.size()){check_small(b);return;}
    for(Z t=std::max(i,i?b[i-1]:Z{0});t<=b.size();++t){b[i]=t;caps(b,i+1);}
}
static Caps fixed(Z n,Z k){Caps b(n);for(Z i=0;i<n;++i)b[i]=i+std::min(k,n-i);return b;}
int main(){
    for(Z n=0;n<=5;++n){Caps b(n);caps(b,0);}
    for(Z n=0;n<=7;++n)for(Z k=0;k<=n+1;++k)check_small(fixed(n,k),static_cast<int>(k));
    const Values p4(4);
    auto oldfirst=length_capped_range_increment_plan(p4,Values{1,2,1,1},3);
    assert(oldfirst && oldfirst->count.lo==2); // newest-first would need three
    auto barriers=right_capped_range_increment_plan(p4,Values(4,1),Caps{2,2,4,4});
    assert(barriers && barriers->count.lo==2);
    assert(!length_capped_range_increment_count(Values{0},Values{-1},1));
    assert(!length_capped_range_increment_plan(Values{0},Values{},1));
    assert(!right_capped_range_increment_plan(Values{0},Values{1},Caps{0}));
    assert(!length_capped_range_increment_plan(Values{0},Values{1},0));
    assert(length_capped_range_increment_plan(Values{-4},Values{-4},0)->batches.empty());
    for(const Caps& invalid:std::vector<Caps>{{4,3,4,4},{1,1,1,4},{1,5,5,5},{1,2,3}}){
        bool threw=false;try{(void)right_capped_range_increment_plan(p4,p4,invalid);}
        catch(const std::invalid_argument&){threw=true;}assert(threw);
    }
    const Z n=200001;Values a(n,std::numeric_limits<I>::min()),q(n,std::numeric_limits<I>::max());
    for(Z k:{Z{1},Z{997},std::numeric_limits<Z>::max()}){
        const Z blocks=1+(n-1)/k;
        const auto u=static_cast<U>(blocks);UnitRangeAdditionCount e{u-1,U{0}-u};
        auto plan=length_capped_range_increment_plan(a,q,k);
        assert(plan && plan->count==e && plan->batches.size()==blocks);
        assert(length_capped_range_increment_count(a,q,k)==e);replay(a,q,fixed(n,k),*plan);
    }
    Values alt(n);for(Z i=0;i<n;++i)alt[i]=i%2?q[i]:a[i];
    auto p=length_capped_range_increment_plan(a,alt,963);
    const U blocks=n/2;UnitRangeAdditionCount e{blocks-1,U{0}-blocks};
    assert(p && p->count==e && p->batches.size()==blocks);replay(a,alt,fixed(n,963),*p);
    std::cout<<count_checks<<" demand/cap BFS comparisons, extreme batches replayed\n";
}
