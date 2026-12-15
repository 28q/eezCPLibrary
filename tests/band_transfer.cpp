#include "../fast/dp/BandTransfer.hpp"
#include <cassert>
#include <random>
#include <vector>
using namespace eez::fast::band;
template<int M>
struct Field {
    int v;
    explicit Field(int a):v(a%M){}
    Field operator+(Field b)const{return Field(v+b.v);}
    Field operator*(Field b)const{return Field(v*b.v);}
    bool operator==(const Field&)const=default;
    Field inv()const{
        for(int i=1;i<M;++i)if((v*i)%M==1)return Field(i);
        throw std::domain_error("cannot invert zero");
    }
};
using F=Field<1009>;using V=std::vector<F>;
const auto naive=[](const auto& a,const auto& b){
    using T=typename std::decay_t<decltype(a)>::value_type;
    std::vector<T> c(a.size()+b.size()-1,T(0));
    for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];
    return c;
};
int main(){
    std::mt19937 rng(30293);
    for(int tc=0;tc<750;++tc){
        int n=1+rng()%35,m=1+rng()%30;
        if(tc%7==0){n=81+rng()%115;m=81+rng()%115;}
        std::vector<int> lo(n),hi(n,m);
        if(tc%4){
            int a=0,b=0;
            for(int i=0;i<n;++i){
                a=std::min(m,a+int(rng()%4==0));
                b=std::min(m,std::max(a,b+int(rng()%2)));
                lo[i]=a;hi[i]=b;
            }
        }
        V left(m,F(0)),bottom(n,F(0));
        for(auto& x:left)x=F(rng()%100);
        for(auto& x:bottom)x=F(rng()%100);
        struct Location{int x,y;};
        std::vector<Location> order;
        for(int x=0;x<n;++x)for(int y=0;y<m;++y)order.push_back({x,y});
        std::shuffle(order.begin(),order.end(),rng);
        std::vector<Touch<F>> p;
        for(int j=0;j<std::min(n*m,int(rng()%16));++j){
            auto [x,y]=order[j];p.push_back({x,y,F(rng()%9),F(rng()%30)});
        }
        if(tc%7==0&&tc%4==0)p.clear(); // exercise a large full rectangle's convolution
        auto z=transfer(lo,hi,left,bottom,p,naive);
        std::vector<V> dp(n,V(m,F(0)));
        V obs(p.size(),F(0));
        for(int y=0;y<m;++y)for(int x=0;x<n;++x){
            if(lo[x]<=y&&y<hi[x]){
                dp[x][y]=(x?dp[x-1][y]:left[y])+(y?dp[x][y-1]:bottom[x]);
                for(size_t j=0;j<p.size();++j)if(p[j].x==x&&p[j].y==y){
                    dp[x][y]=p[j].scale*dp[x][y]+p[j].bias;obs[j]=dp[x][y];
                }
            }
        }
        assert(z.right==dp.back()&&z.values==obs);
        for(int i=0;i<n;++i)assert(z.top[i]==dp[i].back());
    }
    for(int tc=0;tc<500;++tc){
        int n=rng()%10,m=1+rng()%11;
        std::vector<int> a(n),b(n);
        for(int i=0;i<n;++i){a[i]=rng()%(m+1);b[i]=a[i]+rng()%(m+1-a[i]);}
        V dp(m,F(1));
        for(int i=0;i<n;++i){
            V next(m,F(0));
            for(int j=0;j<m;++j)if(a[i]<=j&&j<b[i]){
                if(i==0)next[j]=F(1);else for(int k=0;k<=j;++k)next[j]=next[j]+dp[k];
            }
            dp.swap(next);
        }
        F expected(n==0);if(n)for(auto x:dp)expected=expected+x;
        assert(count<F>(m,a,b,naive)==expected);
    }
    int bad=0;
    try{(void)transfer({0},{1},V{F(0)},V{},std::vector<Touch<F>>{},naive);}
    catch(const std::invalid_argument&){++bad;}
    try{(void)transfer({1,0},{1,1},V{F(0)},V(2,F(0)),std::vector<Touch<F>>{},naive);}
    catch(const std::invalid_argument&){++bad;}
    try{(void)transfer({0},{1},V{F(0)},V{F(0)},std::vector<Touch<F>>{{1,0,F(1),F(0)}},naive);}
    catch(const std::out_of_range&){++bad;}
    try{(void)transfer({0},{1},V{F(0)},V{F(0)},std::vector<Touch<F>>(2,{0,0,F(1),F(0)}),naive);}
    catch(const std::invalid_argument&){++bad;}
    try{
        using T=Field<5>;
        (void)transfer({0,0,0},{4,4,4},std::vector<T>(4,T(0)),std::vector<T>(3,T(0)),std::vector<Touch<T>>{},naive);
    }catch(const std::domain_error&){++bad;}
    try{
        (void)transfer(std::vector<int>(81,0),std::vector<int>(81,81),V(81,F(1)),V(81,F(0)),
                       std::vector<Touch<F>>{},[](const V&,const V&){return V{};});
    }catch(const std::invalid_argument&){++bad;}
    assert(bad==6);
}
