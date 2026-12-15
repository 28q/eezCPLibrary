#include "../fast/convolution/Torus.hpp"
#include <cassert>
#include <numeric>
#include <random>
using T=eez::fast::Torus;
using V=T::Vec;
using U=std::uint32_t;
using W=std::uint64_t;

U power(U x,int k,U p){U r=1;while(k--)r=W(r)*x%p;return r;}
int pos(int a,int b,const std::vector<int>& dims,bool sub=false){
    int i=0,stride=1;
    for(int d:dims){i+=stride*((a%d+(sub?d-b%d:b%d))%d);a/=d;b/=d;stride*=d;}
    return i;
}
V convolution(const V&a,const V&b,const std::vector<int>& d,U p){
    V c(a.size());
    for(int i=0;i<int(a.size());++i)for(int j=0;j<int(b.size());++j){
        int k=pos(i,j,d);c[k]=(W(c[k])+W(a[i])*b[j])%p;
    }
    return c;
}
V dft(const V&a,const std::vector<int>& dims,U p){
    U g=1;
    for(;;++g){
        U x=g,k=1;
        while(x!=1){x=W(x)*g%p;++k;}
        if(k==p-1)break;
    }
    V y(a.size());
    for(int i=0;i<int(a.size());++i)for(int j=0;j<int(a.size());++j){
        U f=1;
        int x=i,z=j;
        for(int d:dims){
            auto root=power(g,(p-1)/d,p);
            f=W(f)*power(root,x%d*(z%d)%d,p)%p;
            x/=d;z/=d;
        }
        y[i]=(W(y[i])+W(a[j])*f)%p;
    }
    return y;
}
std::pair<int,bool> linear(const V& k,const V& rhs,const std::vector<int>& d,U p){
    int n=int(k.size()),r=0;
    std::vector<V>a(n,V(n+1));
    for(int i=0;i<n;++i){
        for(int j=0;j<n;++j)a[i][j]=k[pos(i,j,d,true)];
        a[i][n]=rhs[i];
    }
    for(int j=0;j<n;++j){
        int u=r;while(u<n&&!a[u][j])++u;
        if(u==n)continue;
        std::swap(a[u],a[r]);
        U inv=power(a[r][j],p-2,p);
        for(int i=r+1;i<n;++i){
            U b=W(a[i][j])*inv%p;
            for(int t=j;t<=n;++t)a[i][t]=(W(a[i][t])+p-W(b)*a[r][t]%p)%p;
        }
        ++r;
    }
    for(int i=r;i<n;++i)if(a[i][n])return {r,false};
    return {r,true};
}
int main(){
    std::mt19937 gen(6448);
    for(int t=0;t<320;++t){
        U p=t%3==0?31:t%3==1?17:2;
        std::vector<int>d;
        if(p==31)d={2,3,1,5};
        if(p==17)d={2,4,2};
        T plan(p,d);
        int n=std::accumulate(d.begin(),d.end(),1,[](int a,int b){return a*b;});
        V a(n),b(n);
        for(int i=0;i<n;++i){a[i]=t%7==0?0:gen()%p;b[i]=gen()%p;}
        auto h=plan.forward(a);
        assert(h==dft(a,d,p)&&plan.inverse(h)==a);
        auto c=convolution(a,b,d,p);assert(plan.multiply(a,b)==c);
        V z(n);z[0]=1;int k=t%5;
        for(int i=0;i<k;++i)z=convolution(z,a,d,p);
        assert(plan.power(a,k)==z);
        for(const V& rhs:{b,c}){
            auto [rank,ok]=linear(a,rhs,d,p);
            auto s=plan.solve(a,rhs);
            assert(rank==s.rank&&ok==(s.obstruction<0));
            if(ok)assert(convolution(a,s.values,d,p)==rhs);
            else{
                assert(s.values.empty());auto h0=plan.forward(rhs);
                int j=0;while(h[j]||!h0[j])++j;
                assert(s.obstruction==j);
            }
        }
    }
    for(auto [p,d]:std::vector<std::pair<U,std::vector<int>>>{ {998244353,{119,2}}, {754974721,{180,2}}, {998244353,{128,7}} }){
        T plan(p,d);V a(d[0]*d[1]),b=a;
        for(std::size_t i=0;i<a.size();++i){a[i]=p-1-gen()%10000;b[i]=gen()%p;}
        assert(plan.multiply(a,b)==convolution(a,b,d,p));
        assert(plan.inverse(plan.forward(a))==a);
        b.assign(a.size(),0);b[1]=1;
        auto shift=plan.power(b,UINT64_MAX);
        for(std::size_t j=0;j<shift.size();++j)assert(shift[j]==(j==UINT64_MAX%d.front()?1U:0U));
    }
    bool caught=false;
    try{T x(21,{1});}catch(const std::invalid_argument&){caught=true;}
    assert(caught);caught=false;
    try{T x(998244353,{1<<21});}catch(const std::length_error&){caught=true;}
    assert(caught);caught=false;
    try{T(5,{2}).forward({0,5});}catch(const std::invalid_argument&){caught=true;}
    assert(caught);
}
