#include "../fast/dp/SparseAffineChain.hpp"
#include <array>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <random>
#include <string_view>
using S=eez::fast::SparseAffineChain; using W=S::Wide; using I=S::I64; using V=std::vector<S::Anchor>;
// Independent sorted quadratic scan. Coordinates/scores in these benchmarks are
// deliberately small enough for a faster signed 64-bit baseline.
static I brute(V a,S::Gap x,S::Gap y){
    std::sort(a.begin(),a.end(),[](auto s,auto t){return s.row!=t.row?s.row<t.row:s.col<t.col;});
    auto gap=[](I d,S::Gap g){return d==1?I(0):g.open+(d-2)*g.extend;};
    std::vector<I> dp(a.size()); I ans=0;
    for(std::size_t i=0;i<a.size();++i){
        I best=0;
        for(std::size_t j=0;j<i && a[j].row<a[i].row;++j) {
            if(a[j].col>=a[i].col || dp[j]<=0) continue;
            best=std::max(best,dp[j]-gap(a[i].row-a[j].row,x)-gap(a[i].col-a[j].col,y));
        }
        ans=std::max(ans,dp[i]=best+a[i].score);
    }
    return ans;
}
template<class F> static std::pair<W,double> timed(F&& f,int repeats){
    auto a=std::chrono::steady_clock::now(); W s=0;
    for(int i=0;i<repeats;++i) s+=f();
    auto b=std::chrono::steady_clock::now();
    return {s,std::chrono::duration<double,std::micro>(b-a).count()/repeats};
}
static void run(std::string_view name,const V& a,S::Gap x,S::Gap y,int rep=1){
    auto plain=[&]{return W(brute(a,x,y));};
    auto fast=[&]{return S::solve(a,x,y,false).score;};
    if(plain()!=fast())std::abort();
    std::array<double,5> p{},f{};
    for(int i=0;i<5;++i){
        std::pair<W,double> u,v;
        if(i%2==0){u=timed(plain,rep); v=timed(fast,rep);}
        else {v=timed(fast,rep); u=timed(plain,rep);}
        if(u.first!=v.first)std::abort();
        p[i]=u.second; f[i]=v.second;
    }
    std::sort(p.begin(),p.end());std::sort(f.begin(),f.end());
    std::cout<<name<<" "<<a.size()<<" scalar_us "<<p[2]<<" fast_us "<<f[2]<<" ratio "<<p[2]/f[2]<<'\n';
}
int main(){
    std::mt19937_64 gen(4771188);
    auto random=[&](int n,int range){V a(n);for(auto& p:a)p={I(gen()%range),I(gen()%range),I(gen()%600)-100};return a;};
    std::cout<<std::fixed<<std::setprecision(2);
    run("tiny",random(16,30),{70,1},{50,3},400);
    run("sparse",random(4096,36000),{70,1},{50,3});
    run("clustered",random(4096,256),{70,1},{50,3});
    run("linear",random(4096,1300),{2,2},{3,3});
    V a=random(4096,8000); for(auto& p:a) p.row=0;
    run("same-row-control",a,{70,1},{50,3});
}
