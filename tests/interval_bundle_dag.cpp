#include "../fast/dp/IntervalBundleDAG.hpp"
#include <array>
#include <cassert>
#include <map>
#include <random>
struct Modular {
    using value_type=int;
    int zero()const{return 0;}
    int one()const{return 1;}
    int add(int a,int b)const{return (a+b)%997;}
    int mul(int a,int b)const{return a*b%997;}
    int draw(std::mt19937& r)const{return r()%997;}
};
struct MinPlus {
    using value_type=int;
    int zero()const{return 1000000;}
    int one()const{return 0;}
    int add(int a,int b)const{return std::min(a,b);}
    int mul(int a,int b)const{return a==zero()||b==zero()?zero():a+b;}
    int draw(std::mt19937& r)const{return int(r()%30)-15;}
};
struct Matrix {
    using value_type=std::array<int,4>;
    value_type zero()const{return {};}
    value_type one()const{return {1,0,0,1};}
    value_type add(value_type a,value_type b)const{
        for(int i=0;i<4;++i)a[i]=(a[i]+b[i])%11;
        return a;
    }
    value_type mul(value_type a,value_type b)const{
        value_type c{};
        for(int i=0;i<2;++i)for(int j=0;j<2;++j)for(int k=0;k<2;++k)
            c[2*i+j]=(c[2*i+j]+a[2*i+k]*b[2*k+j])%11;
        return c;
    }
    value_type draw(std::mt19937& r)const{return {int(r()%11),int(r()%11),int(r()%11),int(r()%11)};}
};
template<class O>
void fuzz(int seed,O ops){
    using Index=eez::fast::IntervalBundleDAG<O>;
    using T=typename O::value_type;
    struct E{int l,r,s,t; T w;};
    std::mt19937 rng(seed);
    for(int tc=0;tc<125;++tc){
        int n=2+rng()%24;T skip=tc%5==0?ops.zero():ops.draw(rng);
        Index g(n,skip,ops);std::map<int,E> live;
        for(int q=0;q<10;++q){
            int id=int(rng()%13)-6;
            if(rng()%4==0){assert(g.erase(id)==(live.erase(id)!=0));}
            else{
                int l=rng()%(n-1),r=l+1+rng()%(n-l-1);
                int s=r+rng()%(n-r),t=s+1+rng()%(n-s);
                T w=ops.draw(rng);
                live.insert_or_assign(id,E{l,r,s,t,w});g.set(id,l,r,s,t,w);
            }
            assert(g.size()==int(live.size()));
            std::vector<typename Index::Seed> seeds;
            std::vector<typename Index::Interval> targets{ {0,n},{0,0},{n,n} };
            std::vector<T> dp(n,ops.zero());
            for(int z=0;z<5;++z){
                int l=rng()%(n+1),r=l+rng()%(n+1-l);auto v=ops.draw(rng);
                seeds.push_back({l,r,v});
                for(int i=l;i<r;++i)dp[i]=ops.add(dp[i],v);
                int s=rng()%(n+1),t=s+rng()%(n+1-s);targets.emplace_back(s,t);
            }
            for(int i=0;i<n;++i){
                if(i+1<n)dp[i+1]=ops.add(dp[i+1],ops.mul(dp[i],skip));
                for(const auto& [id0,e]:live){
                    (void)id0;
                    if(e.l<=i&&i<e.r)for(int j=e.s;j<e.t;++j)
                        dp[j]=ops.add(dp[j],ops.mul(dp[i],e.w));
                }
            }
            auto got=g.evaluate(seeds,targets);
            for(size_t j=0;j<targets.size();++j){
                auto [l,r]=targets[j];T want=ops.zero();
                for(int i=int(l);i<r;++i)want=ops.add(want,dp[i]);
                assert(want==got[j]);
            }
        }
    }
}
int main(){
    fuzz(441,Modular{});fuzz(442,MinPlus{});fuzz(443,Matrix{});
    using I=eez::fast::IntervalBundleDAG<Modular>;
    I zero(0,1,{});
    assert(zero.evaluate({},{}).empty()&&zero.fold(0,0,0,0)==0);
    const long long n=LLONG_MAX;
    I chain(n,1,{});
    assert(chain.path(0,n-1)==1&&chain.path(n-1,0)==0);
    assert(chain.fold(0,n,0,n)==int((__int128_t(n)*( __int128_t(n)+1)/2)%997));
    I huge(n,0,{});
    auto mid=n/2;huge.set(7,0,mid,mid,n,13);
    assert(huge.fold(0,mid,mid,n)==int((mid%997)*((n-mid)%997)*13%997));
    int rejected=0;
    try{huge.set(7,0,mid,1,8,1);}catch(const std::invalid_argument&){++rejected;}
    try{(void)huge.path(-1,0);}catch(const std::out_of_range&){++rejected;}
    try{(void)huge.fold(3,2,0,3);}catch(const std::invalid_argument&){++rejected;}
    try{(void)I(-1,0,{});}catch(const std::invalid_argument&){++rejected;}
    assert(rejected==4 && huge.path(3,n-1)==13);
}
