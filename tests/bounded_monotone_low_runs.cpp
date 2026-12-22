#include "fast/convolution/BoundedMonotoneMinPlus.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <random>
#include <vector>

namespace d=eez::fast::bounded_monotone_min_plus_detail::periodic_low_runs;
using U=std::uint32_t;
using I=__int128_t;
using U64=std::uint64_t;

template<class T>
std::vector<T> brute(const std::vector<T>& a,const std::vector<T>& b){
    std::vector<T> out(a.size()+b.size()-1,~T(0));
    for(std::size_t i=0;i<a.size();++i)
        for(std::size_t j=0;j<b.size();++j)out[i+j]=std::min(out[i+j],T(a[i]+b[j]));
    return out;
}

template<class T>
d::Plan<T> forced(const std::vector<T>& a,int other,int d0,T cut){
    std::vector<int> low;
    T high=~T(0);
    for(int i=0;i<int(a.size());++i)if(a[i]<=cut)low.push_back(i);else high=std::min(high,a[i]);
    assert(!low.empty()&&low.size()<a.size());
    const auto p=d::canonical_plan(a,low,d0,high,d::window_work(a,low,d0,other));
    std::vector<int> indices;
    for(const auto& run:p.runs)
        for(int z=0;z<run.count;++z){
            const int i=run.first+z*d0;
            assert(0<=i&&i<int(a.size())&&a[i]==run.value);
            indices.push_back(i);
        }
    std::sort(indices.begin(),indices.end());
    assert(indices==low);
    return p;
}

void small(){
    std::mt19937_64 rng(438889);
    for(int caseid=0;caseid<16000;++caseid){
        const int n=2+int(rng()%67),m=2+int(rng()%62),p=1+int(rng()%73),q=1+int(rng()%74);
        const U cap=1+U(rng()%17);
        auto make=[&](int sz,int period){
            std::vector<U> vals(sz),lane(period);
            for(U& x:lane)x=U(rng()%32);
            for(int i=0;i<sz;++i)vals[i]=rng()%5?lane[i%period]:U(rng()%32); // scattered holes/low inserts
            vals[0]=0;vals[1]=100;
            return vals;
        };
        const auto a=make(n,p),b=make(m,q);
        const auto ap=forced(a,m,p,cap),bp=forced(b,n,q,cap);
        d::Statistics stats;
        const auto expect=brute(a,b);
        const auto actual=d::solve_with_plans(a,b,ap,bp,~U64(0),&stats);
        assert(actual==expect);
        const auto capped=d::solve_with_plans(a,b,ap,bp,0);
        if(stats.remaining_work)assert(capped.empty());
        else assert(capped==expect);
    }
    {
        // The largest valid output can equal the ordinary sentinel bit pattern.
        using W=std::uint64_t;
        constexpr W v=std::numeric_limits<W>::max()/2;
        const std::vector<W> a{0,v,v-1,v,v,v-7},b{1,v+1,v+1,v+1,v-2};
        const auto pa=forced(a,int(b.size()),3,W(0)),pb=forced(b,int(a.size()),2,W(1));
        assert(d::solve_with_plans(a,b,pa,pb,100)==brute(a,b));
    }
}


template<class T>
void check_plan(const std::vector<T>& a,const d::Plan<T>& p,T cut){
    std::vector<unsigned char> used(a.size());
    const auto see=[&](const auto& z,int j){
        const int i=z.first+j*p.period;
        assert(0<=i&&i<int(a.size())&&a[i]==z.value&&a[i]<=cut);
        assert(++used[i]==1);
    };
    for(const auto& z:p.runs)for(int j=0;j<z.count;++j)see(z,j);
    for(const auto& z:p.holes)
        for(int j=0;j<z.stem.count;++j)if(z.allowed[j])see(z.stem,j);
    for(std::size_t i=0;i<a.size();++i)assert(bool(used[i])==(a[i]<=cut));
}

void hole_repairs(){
    std::mt19937_64 rng(4281153);
    std::uint64_t repairs=0,rmq_cases=0;
    for(int n=1;n<=257;++n){
        std::vector<std::uint64_t> vals(n);
        for(auto& x:vals)x=rng()%41;
        const d::Blocks<std::uint64_t> rmq(vals);
        for(int l=0;l<n;++l)for(int r=l+1,m=l;r<=n;++r){
            if(vals[r-1]<vals[m])m=r-1;
            const int q=rmq.min_pos(l,r);
            assert(l<=q&&q<r&&vals[q]==vals[m]);
            ++rmq_cases;
        }
    }
    for(int it=0;it<360;++it){
        const int p=2+int(rng()%9),q=2+int(rng()%9);
        const int n=83*p+int(rng()%p),m=82*q+int(rng()%q);
        const auto make=[&](int sz,int period,int phase){
            std::vector<std::uint64_t> a(sz);
            const unsigned hole_count=unsigned(5+rng()%6);
            for(int i=0;i<sz;++i){
                const unsigned block=unsigned(i/period);
                const bool low=(i%period)==phase;
                const bool removed=block%(hole_count+1)==4;
                if(low&&!removed)a[i]=1;
                else if(low&&removed&&block%2==0)a[i]=9;
                else if(!low&&rng()%19==0)a[i]=rng()%10;
                else a[i]=(it%3==0?std::numeric_limits<std::uint64_t>::max()/2-100:200)+rng()%50;
            }
            return a;
        };
        const auto a=make(n,p,int(rng()%unsigned(p))),b=make(m,q,int(rng()%unsigned(q)));
        auto ap=forced(a,m,p,std::uint64_t(16)),bp=forced(b,n,q,std::uint64_t(16));
        d::fold_holes(a,ap,m);d::fold_holes(b,bp,n);
        assert(!ap.holes.empty()&&!bp.holes.empty());
        check_plan(a,ap,std::uint64_t(16));check_plan(b,bp,std::uint64_t(16));
        d::Statistics stats;
        assert((d::solve_with_plans(a,b,ap,bp,~U64(0),&stats)==brute(a,b)));
        repairs+=stats.repair_queries;
        // Verify exactly this side's partial convolution without certificate
        // or the other orientation being able to repair an invalid witness.
        std::vector<U64> actual(n+m-1,~U64(0)),want(n+m-1,~U64(0));
        for(int i=0;i<n;++i)if(a[i]<=16)
            for(int j=0;j<m;++j)want[i+j]=std::min(want[i+j],a[i]+b[j]);
        U64 local=0;
        assert(d::apply_runs(ap,b,actual,local,~U64(0))&&actual==want);
        if(local){
            local=0;
            std::fill(actual.begin(),actual.end(),~U64(0));
            assert((!d::apply_runs(ap,b,actual,local,0))&&local==1);
        }
    }
    assert(repairs>100'000);
    std::cout<<rmq_cases<<" interval argmins, 360 hole partition/allowed witness/cap trials, "
             <<repairs<<" exact repair calls\n";
}


void isolated_singles(){
    std::mt19937_64 rng(9948);
    for(int c=0;c<75;++c){
        const int n=260+int(rng()%300),m=247+int(rng()%310);
        auto make=[&](int size,int d,int sparse){
            std::vector<U> a(size);
            for(int i=0;i<size;++i){
                if(i%d==1&&i/d%7!=3)a[i]=1;
                else if((i*7+1)%5==0&&rng()%5!=0)a[i]=U(rng()%9);
                else a[i]=sparse?100+U(rng()%90):11+U(rng()%9);
            }
            return a;
        };
        const auto a=make(n,3,c%2),b=make(m,5,(c%4)>=2);
        auto pa=forced(a,m,3,U(9)),pb=forced(b,n,5,U(9));
        d::fold_holes(a,pa,m);d::fold_holes(b,pb,n);
        assert(!pa.holes.empty()&&!pb.holes.empty());
        check_plan(a,pa,U(9));check_plan(b,pb,U(9));
        std::vector<U> scores(n+m-1,~U(0)),want(n+m-1,~U(0));
        U64 repairs=0;
        assert(d::apply_runs<true>(pa,b,scores,repairs,~U64(0)));
        assert(d::apply_runs<true>(pb,a,scores,repairs,~U64(0)));
        d::Statistics s;
        d::finish_isolated(pa,pb,a,b,scores,&s);
        for(int i=0;i<n;++i)for(int j=0;j<m;++j)if(a[i]<=9||b[j]<=9)
            want[i+j]=std::min(want[i+j],a[i]+b[j]);
        // Extra high-high pairs from dense shifted loops are impossible:
        // each such loop is anchored at an actual low singleton.
        assert(scores==want);
        assert(s.single_pairs>500);
        assert(d::solve_with_plans(a,b,pa,pb,~U64(0))==brute(a,b));
    }
}

std::vector<U> large_input(int n,int period,int width,int errors,U64 seed){
    std::mt19937_64 rng(seed);
    std::vector<U> a(n);
    std::vector<int> yes,no;
    for(int i=0;i<n;++i){
        const bool low=i%period<width;
        a[i]=low?0:U(70+rng()%83);
        if(i!=0&&i+1<n)(low?yes:no).push_back(i);
    }
    std::shuffle(yes.begin(),yes.end(),rng);std::shuffle(no.begin(),no.end(),rng);
    for(int i=0;i<errors&&i<int(yes.size());++i)a[yes[i]]=81+U(rng()%67);
    for(int i=0;i<errors&&i<int(no.size());++i)a[no[i]]=U(rng()%3==0?0:1);
    return a;
}
void full(){
    constexpr int n=8219,m=8353;
    struct Fixture{int p,q,w,e;};
    for(const auto f:{Fixture{193,193,5,0},Fixture{97,151,5,7},Fixture{719,997,5,4}}){
        const auto a=large_input(n,f.p,f.w,f.e,43),b=large_input(m,f.q,f.w,f.e,912);
        const auto want=brute(a,b);
        d::Statistics stats;
        const auto lane=d::product(a,b,&stats);
        if(!lane.empty())assert(lane==want);
        assert(!lane.empty());
        std::vector<std::int64_t> x(n),y(m);
        const auto lower=std::numeric_limits<std::int64_t>::min();
        const auto upper=std::numeric_limits<std::int64_t>::max()-163LL*m-256;
        for(int i=0;i<n;++i)x[i]=lower+163LL*i+a[i];
        for(int i=0;i<m;++i)y[i]=upper+163LL*i+b[i];
        const auto z=eez::fast::bounded_monotone_min_plus(x,y);
        for(int k=0;k<int(z.size());++k)
            assert(z[k]==I(lower)+I(upper)+163LL*k+want[k]);
        std::cout<<"full periodic p="<<f.p<<'/'<<f.q<<" actual="<<stats.pa<<'/'<<stats.pb
                 <<" runs="<<stats.groups_a<<'/'<<stats.groups_b
                 <<" holes="<<stats.holes_a<<':'<<stats.holes_b<<':'<<stats.repair_queries
                 <<" tail="<<stats.unresolved<<'/'<<stats.remaining_work<<std::endl;
    }
}
void one_side(){
    constexpr int n=8297,m=8229;
    std::mt19937_64 rng(614);
    for(int which=0;which<8;++which){
        auto a=large_input(n,193,5,which%2?17:0,1983);
        std::vector<U> b(m);
        const bool sparse=which>=4;
        if(sparse){
            for(U& x:b)x=U(90+rng()%63);
            b[m/2]=0;
        }else{
            for(U& x:b)x=U(rng()%153);
            for(int i=0;i<100;++i)b[rng()%b.size()]=0;
        }
        const auto z=brute(a,b);
        if(which%4>=2)std::swap(a,b);
        d::Statistics stats;
        const auto real=d::product(a,b,&stats);
        assert(real==z);
        if(which%4==0){
            const auto lo=std::numeric_limits<std::int64_t>::min();
            const auto hi=std::numeric_limits<std::int64_t>::max()-std::int64_t(b.size())*163-256;
            std::vector<std::int64_t> x(a.size()),y(b.size());
            for(int i=0;i<int(a.size());++i)x[i]=lo+163LL*i+a[i];
            for(int i=0;i<int(b.size());++i)y[i]=hi+163LL*i+b[i];
            const auto full_result=eez::fast::bounded_monotone_min_plus(x,y);
            for(int k=0;k<int(z.size());++k)assert(full_result[k]==I(lo)+hi+163LL*k+z[k]);
        }
        const auto smallSide=sparse?1:0;
        assert((stats.pa>1&&stats.pb==smallSide)||(stats.pa==smallSide&&stats.pb>1));
    }
    std::cout<<"8 asymmetric full independent quadratic arrays incl rare minima and mirror\n";
}


void sparse_asymmetric(){
    const int n=8500,m=8229;
    std::vector<U> a(n,83),b(m,110);
    for(int i=0;i<n;i+=17)a[i]=0;
    const auto pa=forced(a,m,17,U(0));
    const auto ref=[&]{return brute(a,b);};
    for(int j=0;j<17;++j)b[j]=b[m/2+j]=b[m-17+j]=0;
    {
        d::Statistics stats;
        const auto z=d::sparse_one_side(a,b,pa,U(0),10000,&stats);
        assert(z&&*z==ref()&&stats.sparse_one_side_pairs==500*51);
        const auto fail=d::sparse_one_side(a,b,pa,U(0),0,nullptr);
        assert(fail&&fail->empty());
    }
    std::fill(b.begin(),b.end(),110);
    b[m/2]=0;
    const auto too_many_missing=d::sparse_one_side(a,b,pa,U(0),10000,nullptr);
    assert(too_many_missing&&too_many_missing->empty());

    for(int j=0;j<m;j+=2)b[j]=0;
    const auto too_many_eligible=d::sparse_one_side(a,b,pa,U(0),10000,nullptr);
    assert(!too_many_eligible);
}

int main(int argc,char**){
    small();
    hole_repairs();
    isolated_singles();
    if(argc>1){full();one_side();sparse_asymmetric();}
    std::cout<<"16,001 exact small coefficient/witness-coverage sets and requested full residue/production integration passed.\n";
}
