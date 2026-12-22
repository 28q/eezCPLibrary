#include "fast/convolution/SparseNonnegativeConvolution.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <deque>
#include <functional>
#include <iostream>
#include <limits>
#include <map>
#include <random>
#include <vector>
using namespace eez::fast;
namespace d=eez::fast::sparse_nonnegative_detail;
using T=SparseNonnegativeTerm;
using V=std::vector<T>;
using U=std::uint64_t;
using W=__uint128_t;
using Status=SparseNonnegativeStatus;

static std::size_t tables=0,checked_buckets=0,public_cases=0,public_terms=0;
static std::mt19937_64 rnd(115410382961ULL);
static U mass(const V& v){U sum=0;for(auto t:v)sum+=t.coefficient;return sum;}
static V naive(const V& a,const V& b){
    std::map<U,W> m;
    for(auto x:a)for(auto y:b)m[x.exponent+y.exponent]+=W(x.coefficient)*y.coefficient;
    V out;
    for(auto [e,c]:m)if(c){assert(c<=std::numeric_limits<U>::max());out.push_back({e,U(c)});}
    return out;
}
static void check_table(const d::RetainedFold& f,const V& want,bool all_singletons=false){
    struct Bucket{U c=0,e=0;W q=0;std::size_t count=0;};
    ++tables;
    std::vector<Bucket> bins(f.m);
    std::vector<std::vector<U>> sq(f.field_count,std::vector<U>(f.m));
    for(auto t:want){
        if(!t.coefficient)continue;
        const auto h=t.exponent%f.m;
        auto& b=bins[h];
        b.c+=t.coefficient;b.q+=W(t.coefficient)*(t.exponent/f.m);b.e=t.exponent;++b.count;
        for(std::size_t j=0;j<f.field_count;++j){
            const U p=d::fields[j].p,z=t.exponent%p;
            sq[j][h]=(sq[j][h]+(t.coefficient%p)*z%p*z%p)%p;
        }
    }
    std::size_t occupancy=0;
    for(std::size_t i=0;i<f.m;++i){
        const auto x=bins[i];
        const auto guess=f.guess(i);
        const auto at=f.row(i);
        if(at==d::RetainedFold::absent){assert(x.c==0);continue;}
        assert(f.mass[at]==x.c&&f.first(at)==x.q);
        if(x.c){
            ++occupancy;
            for(std::size_t j=0;j<f.field_count;++j)assert(f.second[j][at]==sq[j][i]);
        }
        if(guess.term.coefficient)assert(x.count==1&&guess.term.coefficient==x.c&&guess.term.exponent==x.e);
        if(all_singletons&&x.count==1)assert(guess.term.coefficient==x.c);
    }
    assert(occupancy==f.occupied);
    checked_buckets+=f.m;
}
static d::RetainedFold make(const V& a,const V& b,U m,std::size_t len,const V& prior={}){
    return d::build_retained_fold(a,b,mass(a),mass(b),m,len,a.back().exponent+b.back().exponent,
                                  mass(a)*mass(b)-mass(prior),prior,a==b);
}
static U pair_residue(U p,U q,U x,U y){
    for(U t=x;t<p*q;t+=p)if(t%q==y)return t;
    std::abort();
}
static void path_tests(){
    constexpr U p=173,q=181;
    V a{{0,1}},b;
    const std::pair<U,U> path[]={{1,2},{3,2},{3,4},{5,4},{5,6},{7,6},{7,8}};
    for(auto [x,y]:path)b.push_back({pair_residue(p,q,x,y)+p*q*(20+x),11+x+y});
    std::sort(b.begin(),b.end(),d::by_exponent);
    const auto want=naive(a,b);
    std::deque<d::RetainedFold> tabs;
    tabs.push_back(make(a,b,p,512));tabs.push_back(make(a,b,q,512));
    check_table(tabs[0],want,true);check_table(tabs[1],want,true);
    tabs[0].compact();
    check_table(tabs[0],want,true);
    U rem=mass(want);V out;
    assert(!d::peel_retained(tabs,rem,want.size(),out)&&rem==0);
    std::sort(out.begin(),out.end(),d::by_exponent);
    assert(out==want);
    check_table(tabs[0],{});check_table(tabs[1],{});
}
static void width_and_budget(){
    constexpr U max=std::numeric_limits<U>::max();
    const V one{{0,1}},extreme{{1,17},{max-31,max-1024},{max-17,37},{max,43}};
    auto p=make(one,extreme,193,512);
    assert(!p.first128.empty()&&p.first64.empty());
    check_table(p,extreme,true);
    p.compact();
    check_table(p,extreme,true);
    (void)p.remove(extreme[1]);
    check_table(p,{extreme[0],extreme[2],extreme[3]},true);
    auto narrow=make(one,{{0,299},{3,317},{193,117}},193,512);
    assert(!narrow.first64.empty()&&narrow.first128.empty());

    SparseNonnegativeOptions o;
    o.method=SparseNonnegativeMethod::folded;
    o.max_pair_products=0;o.max_transform=1024;o.max_folds=2;
    auto seed=o.seed;
    const U m1=d::prime_bucket(1024,seed), m2=d::prime_bucket(512,seed);
    V b;
    for(U k=0;k<130;++k)b.push_back({m1*m2*k,1+k%11});
    b.push_back({m1*m2*130+1,13}); // breaks the public gcd reduction
    const auto limited=sparse_nonnegative_convolution(one,b,o);
    assert(limited.status==Status::work_limit&&limited.terms.empty()&&
           limited.folds==2&&limited.largest_transform==1024);
    o.max_folds=16;
    const auto full=sparse_nonnegative_convolution(one,b,o);
    assert(full.status==Status::exact&&full.terms==b&&full.folds<=16&&full.largest_transform==1024);
    o.max_transform=63;
    const auto too_small=sparse_nonnegative_convolution(one,b,o);
    assert(too_small.status==Status::work_limit&&too_small.terms.empty()&&too_small.folds==0);
}
template<std::size_t N> static U encode(std::array<U,N> mod,std::array<U,N> r){
    U x=0,n=1;
    for(std::size_t i=0;i<N;++i){
        U k=0;
        while((x+n*k)%mod[i]!=r[i]){++k;assert(k<mod[i]);}
        x+=n*k;n*=mod[i];
    }
    return x;
}
static constexpr U replay_seed=0xe7a12d6b9514f983ULL;
static void short_limit(){
    SparseNonnegativeOptions o;
    o.method=SparseNonnegativeMethod::folded;
    o.max_pair_products=0;o.max_transform=1024;o.max_folds=3;o.seed=replay_seed;
    auto seed=o.seed;
    const U p=d::prime_bucket(1024,seed),q=d::prime_bucket(1024,seed);
    auto small=seed,big=seed;
    const U r=d::prime_bucket(512,small),s=d::prime_bucket(1024,big);
    const std::array<U,4> ms{p,q,r,s};
    assert(p!=q&&s!=q&&s!=p&&r>133&&s>133);
    std::vector<T> a{{0,1}}, b;
    const auto add=[&](U x,U y,U z){
        const U id=b.size();
        b.push_back({encode(ms,std::array{x,y,z,id}),1+id%7});
    };
    for(U j=0;j<=64;++j){
        add(j,j,b.size()+1);
        if(j<64)add(j+1,j,b.size()+1);
    }
    add(65,65,0);add(65,66,0);add(66,65,0);add(66,66,0);
    const auto got=sparse_nonnegative_convolution(a,b,o);
    assert(got.status==SparseNonnegativeStatus::exact&&got.folds==3&&got.largest_transform==1024);
    std::sort(b.begin(),b.end(),d::by_exponent);
    assert(b==got.terms);
    std::cout<<p<<' '<<q<<' '<<r<<' '<<s<<" status="<<int(got.status)
             <<" terms="<<got.terms.size()<<" folds="<<got.folds<<'\n';
}


static void default_limits(){
    SparseNonnegativeOptions o;
    o.method=SparseNonnegativeMethod::folded;
    o.max_transform=1u<<21;o.max_folds=16;o.seed=replay_seed;
    auto seed=o.seed;
    const U p=d::prime_bucket(1024,seed),q=d::prime_bucket(1024,seed);
    auto original=seed;
    const U old=d::prime_bucket(1024,original);
    std::vector<U> scheduled{p,q};
    for(U len: {512,512,512,1024,1024,1024,2048,2048,2048,4096,4096,4096,8192,8192})
        scheduled.push_back(d::prime_bucket(len,seed));
    std::sort(scheduled.begin(),scheduled.end(),std::greater<U>());
    scheduled.erase(std::unique(scheduled.begin(),scheduled.end()),scheduled.end());
    assert(std::find(scheduled.begin(),scheduled.end(),old)==scheduled.end());

    // A four-dimensional 16-point cube. In every C2b prime at least
    // one side length is 0, so all of its projected bins collide.
    // The old sequence's third prime sees the 16 distinct residues.
    std::array<U,4> steps{1,1,1,1};
    for(U prime:scheduled)*std::min_element(steps.begin(),steps.end())*=prime;
    for(U i=0;i<4;++i){
        U k=1;
        while(steps[i]*k%old!=(U(1)<<i))++k;
        steps[i]*=k;
    }
    std::vector<T> a{{0,1}}, b;
    std::vector<bool> left_used(p),right_used(q);
    for(U mask=0;mask<16;++mask){
        U e=0;
        for(U k=0;k<4;++k)if(mask>>k&1)e+=steps[k];
        b.push_back({e,1+mask%7});
        left_used[e%p]=true;right_used[e%q]=true;
        assert(e%old==mask);
    }
    std::vector<U> left,right;
    for(U i=0;i<p;++i)if(!left_used[i])left.push_back(i);
    for(U i=0;i<q;++i)if(!right_used[i])right.push_back(i);
    const auto add=[&](U x,U y){
        const U id=b.size();
        b.push_back({encode(std::array{p,q,old},std::array{left[x],right[y],id}),1});
    };
    for(U j=0;j<=64;++j){
        add(j,j);if(j<64)add(j+1,j);
    }
    const auto got=sparse_nonnegative_convolution(a,b,o);
    assert(got.status==SparseNonnegativeStatus::exact&&got.folds==3&&got.largest_transform==1024);
    std::sort(b.begin(),b.end(),d::by_exponent);
    assert(b==got.terms);
    std::cout<<"default legacy primes "<<p<<' '<<q<<' '<<old<<" status="<<int(got.status)
             <<" terms="<<got.terms.size()<<" folds="<<got.folds<<" largest="<<got.largest_transform<<'\n';
}
int main(){
    short_limit();
    default_limits();
    path_tests();
    width_and_budget();
    constexpr U max=std::numeric_limits<U>::max();
    for(int i=0;i<110;++i){
        const U m=i%2?193:197;
        V a{{0,1}},b;
        for(U j=0;j<27;++j){
            const U e=j<5?j*m+3:rnd()%((U(1)<<61)-1);
            const U c=i%7==0&&j==0?998244353ULL*2013265921ULL:1+rnd()%100;
            b.push_back({e,c});
        }
        if(i%3==0)b.push_back({max,19});
        std::sort(b.begin(),b.end(),d::by_exponent);
        const auto full=naive(a,b);
        auto p=make(a,b,m,512);
        check_table(p,full,true);
        V live=full,known;
        for(int j=0;j<9;++j){
            const std::size_t at=rnd()%live.size();
            known.push_back(live[at]);(void)p.remove(live[at]);
            live.erase(live.begin()+static_cast<std::ptrdiff_t>(at));
            check_table(p,live);
            p.compact();
            check_table(p,live);
        }
        auto restarted=make(a,b,m,512,known);
        check_table(restarted,live,true);
    }
    SparseNonnegativeOptions o;
    o.method=SparseNonnegativeMethod::folded;o.max_transform=1u<<15;o.max_folds=24;
    for(int t=0;t<138;++t){
        V a,b;
        const U n=34+rnd()%62,m=37+rnd()%60;
        for(U i=0;i<n;++i)a.push_back({t%3?rnd()%((U(1)<<58)-1):i*(101000000003ULL)+(i%9),1+rnd()%117});
        for(U i=0;i<m;++i)b.push_back({t%3?rnd()%((U(1)<<58)-1):i*(101000000003ULL)+(i%7),1+rnd()%131});
        if(t%2==0)a.front().coefficient=max/(mass(b)+1)-(mass(a)-a.front().coefficient);
        auto want=naive(a,b);
        const auto got=sparse_nonnegative_convolution(a,b,o);
        if(got.status!=Status::exact||got.terms!=want){
            std::cerr<<"bad "<<t<<" status="<<int(got.status)<<" folds="<<got.folds
                     <<" NTT="<<got.largest_transform<<" expected "<<want.size()<<" got "<<got.terms.size()<<'\n';
            std::abort();
        }
        ++public_cases;public_terms+=got.terms.size();
        if(t%7==0){
            auto restricted=o;restricted.max_output=want.size()-1;
            const auto capped=sparse_nonnegative_convolution(a,b,restricted);
            assert(capped.status==Status::output_limit&&capped.terms.empty());
        }
    }
    std::cout<<"checked sketches "<<tables<<" / buckets "<<checked_buckets
             <<"; public exact "<<public_cases<<" cases / "<<public_terms<<" terms\n";
}
