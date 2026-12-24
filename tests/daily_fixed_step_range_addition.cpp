#include "../daily/algorithm/UnitRangeAdditionTransform.hpp"
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <map>
#include <queue>
#include <random>
using namespace eez::daily;
using Mode=FixedStepRangeAdditionMode;using U=std::uint64_t;using I=std::int64_t;
using V=std::vector<int>;using A=std::vector<I>;

std::map<V,int> bfs(int n,int h,Mode mode,int radius) {
    const V p(n);
    std::map<V,int> d{{p,0}};std::queue<V> q;q.push(p);
    while(!q.empty()){
        V a=q.front();q.pop();int distance=d.at(a);
        if(distance>=radius)continue;
        for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r)for(int s:{1,-1}){
            if(s<0 && mode==Mode::literal_only)continue;
            auto b=a;for(int i=l;i<r;++i)b[i]+=s*h;
            if(d.emplace(b,distance+1).second)q.push(b);
        }
    }
    return d;
}
int main() {
    U cases=0,witness=0;
    for(int n=0,m=1;n<=4;++n,m*=5)for(int h:{-3,-2,-1,0,1,2,3})for(auto mode:{Mode::both_signs,Mode::literal_only}){
        // In [-2,2]^n, if a target can be reached, singleton operations give
        // an upper bound n*floor(2/|h|); BFS itself imposes no coordinate box.
        auto d=bfs(n,h,mode,h?n*(2/std::abs(h)):0);
        for(int v=0;v<m;++v){
            V delta(n),p(n),q(n);int k=v;
            for(int i=0;i<n;++i){delta[i]=k%5-2;k/=5;p[i]=(i*7+v)%19-9;q[i]=p[i]+delta[i];}
            auto it=d.find(delta);auto c=fixed_step_range_addition_count(p,q,h,mode);
            auto w=fixed_step_range_addition_plan(p,q,h,mode);++cases;
            assert(bool(c)==(it!=d.end()) && bool(c)==bool(w));if(!w)continue;
            ++witness;assert(w->count==*c && c->hi==0 && c->lo==U(it->second));U steps=0;V x=p;
            for(auto [l,r,s,t]:w->batches) {
                assert(l<r && r<=x.size() && (s==1 || s==-1) && t>0);
                if(mode==Mode::literal_only)assert(s*h>0);
                for(U j=0;j<t;++j){
                    for(auto i=l;i<r;++i){
                        x[i]+=s*std::abs(h);
                        assert(std::min(p[i],q[i])<=x[i] && x[i]<=std::max(p[i],q[i]));
                    }
                    ++steps;
                }
            }
            assert(x==q && steps==c->lo && w->replay(p)==A(q.begin(),q.end()));
        }
    }
    const I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();
    const U mx=std::numeric_limits<U>::max();
    {
        A p{lo,hi,lo,hi},q{hi,lo,hi,lo};
        auto w=fixed_step_range_addition_plan(p,q,mx);assert(w && w->count.decimal()=="4");
        for(auto b:w->batches)assert(b.repeat==1);
        assert(w->magnitude==mx && w->replay(p)==q && !w->replay(q) && !w->replay(A{}));
        auto minusmax=FixedRangeAdditionStep::negative(mx);
        auto onlyminus=fixed_step_range_addition_plan(A{hi,hi},A{lo,lo},minusmax,Mode::literal_only);
        assert((onlyminus && onlyminus->count.lo==1 && onlyminus->batches[0].delta==-1 &&
                onlyminus->replay(A{hi,hi})==A{lo,lo}));
        assert(!fixed_step_range_addition_count(A{lo},A{hi},minusmax,Mode::literal_only));
        assert(fixed_step_range_addition_count(A{lo},A{hi},minusmax)->lo==1);
        assert(fixed_step_range_addition_plan(A{hi},A{hi},FixedRangeAdditionStep::negative(0))->count.lo==0);
        auto unit=fixed_step_range_addition_plan(p,q,U{1});
        assert((unit && unit->count==UnitRangeAdditionCount{3,mx-3} && unit->replay(p)==q));
        assert(!fixed_step_range_addition_plan(p,q,2) && !fixed_step_range_addition_plan(p,q,mx,Mode::literal_only));
        auto zero=fixed_step_range_addition_plan(p,p,U{0});assert(zero && zero->count.lo==0 && zero->replay(p)==p);
        assert(!fixed_step_range_addition_count(p,q,0) && !fixed_step_range_addition_count(p,A{},0));
        auto neg=fixed_step_range_addition_plan(A{0,hi},A{lo,-1},lo,Mode::literal_only);
        assert((neg && neg->count.lo==1 && neg->magnitude==(U{1}<<63) && neg->batches[0].delta==-1));
        assert((neg->replay(A{0,hi})==A{lo,-1}));
        assert(!fixed_step_range_addition_plan(A{lo},A{0},lo,Mode::literal_only));
        assert(fixed_step_range_addition_plan(A{lo},A{0},lo)->replay(A{lo})==A{0});
        auto even=fixed_step_range_addition_plan(A{lo},A{hi-1},2);
        assert(even && even->batches[0].repeat==(mx/2) && even->replay(A{lo})==A{hi-1});
        for(auto val:{U(0),U(2),mx})assert(fixed_step_range_addition_plan(A{},A{},val)->replay(A{})==A{});
    }
#if defined(__SIZEOF_INT128__)
    using W=__int128_t;
    std::mt19937_64 rng(20261224);U wide_cases=0;
    auto check=[&](I first,I second,auto h,Mode mode){
        W sign=W(h)<0?-1:1,mag=W(h)*sign;
        A p{first,second,lo,0,hi},q{second,first,lo,0,hi};
        if(rng()&1)for(std::size_t i=0;i<p.size();++i){
            W t=W(p[i])+(int(rng()%7)-3)*mag;if(W(lo)<=t && t<=W(hi))q[i]=I(t);else q[i]=p[i];
        }
        W prev=0,sum=0;
        auto abs=[](W x){return x<0?-x:x;};bool yes=true;
        for(std::size_t i=0;i<p.size();++i){
            W v=W(q[i])-p[i];
            if((!mag && v) || (mag && v%mag) || (mode==Mode::literal_only && v*sign<0)){yes=false;break;}
            W k=mag?v/mag:0;sum+=abs(k-prev);prev=k;
        }
        sum=(sum+abs(prev))/2;
        auto c=fixed_step_range_addition_count(p,q,h,mode);auto w=fixed_step_range_addition_plan(p,q,h,mode);
        assert(bool(c)==yes && bool(c)==bool(w));++wide_cases;if(!yes)return;
        assert(w->replay(p)==q && W(c->hi)*(W{1}<<64)+c->lo==sum);
        std::vector<W> a(p.begin(),p.end());
        for(auto [l,r,s,t]:w->batches)for(auto i=l;i<r;++i){
            a[i]+=s*W(t)*mag;
            assert(std::min<W>(p[i],q[i])<=a[i] && a[i]<=std::max<W>(p[i],q[i]));
        }
        assert(std::equal(a.begin(),a.end(),q.begin()));
    };
    const std::array<I,8> vals{lo,lo+1,-1,0,1,2,hi-1,hi};
    const std::array<U,7> steps{0,1,2,255,U{1}<<63,mx-1,mx};
    for(int it=0;it<12000;++it){
        I a=vals[rng()%vals.size()],b=vals[rng()%vals.size()];
        for(auto m:{Mode::both_signs,Mode::literal_only}){
            check(a,b,steps[rng()%steps.size()],m);
            check(a,b,vals[rng()%vals.size()],m);
        }
    }
    std::cout<<wide_cases<<" independent wide arithmetic checks; ";
#endif
    {
        constexpr int n=200000;A a(n),b(n);
        for(int i=0;i<n;++i)b[i]=I(2)*std::min(i,n-1-i);
        auto w=fixed_step_range_addition_plan(a,b,2,Mode::literal_only);
        assert(w && w->count.lo==99999 && w->replay(a)==b);
    }
    std::cout<<cases<<" unrestricted-radius literal-step BFS cases, "<<witness<<" expanded witnesses; 200k replay passed\n";
}
