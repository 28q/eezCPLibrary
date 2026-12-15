#include "../fast/tree/PathActionForest.hpp"
#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <vector>
static constexpr long long mod=998244353;
long long norm(long long x){x%=mod;return x<0?x+mod:x;}
struct Op{
 using value_type=long long;
 struct tag_type{long long a=1,b=0,d=0;};
 long long identity()const{return 0;}
 long long combine(long long a,long long b)const{return norm(a+b);}
 tag_type shifted(tag_type t,int s)const{t.b=norm(t.b+t.d*s);return t;}
 tag_type reversed(tag_type t,int n)const{t=shifted(t,n-1);t.d=norm(-t.d);return t;}
 tag_type compose(tag_type u,tag_type v)const{return {norm(u.a*v.a),norm(u.a*v.b+u.b),norm(u.a*v.d+u.d)};}
 long long apply(tag_type t,long long x,int n)const{
  return norm(t.a*x+norm(t.b*n)+t.d*norm(1LL*n*(n-1)/2));
 }
};
struct Sum {
    using value_type=long long; using tag_type=int;
    long long identity()const{return 0;}
    long long combine(long long a,long long b)const{return a+b;}
    long long apply(int d,long long a,int n)const{return a+d*n;}
    int shifted(int d,int)const{return d;}
    int reversed(int d,int)const{return d;}
    int compose(int a,int b)const{return a+b;}
};
int main(){
    std::mt19937 rng(52917);
    for(int tc=0;tc<200;++tc){
        int n=1+rng()%30;
        std::vector<long long> a(n);
        std::vector<std::vector<unsigned char>> edges(n,std::vector<unsigned char>(n));
        for(auto& x:a)x=rng()%mod;
        eez::fast::PathActionForest f(a,Op{});
        auto path=[&](int u,int v){
            std::vector<int> prev(n,-1),q{u},ret;
            prev[u]=u;
            for(size_t i=0;i<q.size();++i)for(int w=0;w<n;++w)
                if(edges[q[i]][w]&&prev[w]<0){prev[w]=q[i];q.push_back(w);}
            if(prev[v]>=0){
                while(v!=u){ret.push_back(v);v=prev[v];}
                ret.push_back(u);std::reverse(ret.begin(),ret.end());
            }
            return ret;
        };
        for(int step=0;step<570;++step){
            int u=rng()%n,v=rng()%n;
            auto p=path(u,v);
            int op=rng()%7;
            if(op==0){
                assert(f.link(u,v)==p.empty());
                if(p.empty())edges[u][v]=edges[v][u]=1;
            } else if(op==1){
                assert(f.cut(u,v)==bool(edges[u][v]));
                edges[u][v]=edges[v][u]=0;
            } else if(op==2){
                a[u]=rng()%mod;f.set(u,a[u]);
            } else if(op==3||op==4){
                if(!p.empty()){
                    Op::tag_type t{int(rng()%mod),int(rng()%mod),int(rng()%mod)};
                    f.apply(u,v,t);
                    for(int i=0;i<int(p.size());++i)a[p[i]]=norm(t.a*a[p[i]]+t.b+t.d*i);
                }
            } else if(!p.empty()){
                long long expected=0;
                for(int x:p)expected=norm(expected+a[x]);
                assert(f.length(v,u)==int(p.size())&&f.fold(v,u)==expected);
                int k=rng()%p.size();assert(f.kth(v,u,k)==p[p.size()-1-k]);
            }
            assert(f.get(u)==a[u] && f.connected(u,v)==!path(u,v).empty());
        }
    }
    const int n=100001;
    eez::fast::PathActionForest deep(std::vector<long long>(n,1),Sum{});
    for(int v=1;v<n;++v)assert(deep.link(v-1,v));
    deep.apply(n-1,0,2);
    for(int k:{0,2,3,300,90001,3*n}){
        auto ok=[&](long long x){return x<=k;};
        assert(deep.first_failure(0,n-1,ok)==(k==3*n?-1:k/3));
        assert(deep.first_failure(n-1,0,ok)==(k==3*n?-1:n-1-k/3));
    }
    int bad=0;
    try { (void)deep.get(-1); } catch(const std::out_of_range&) {++bad;}
    try { (void)deep.kth(0,0,1); } catch(const std::out_of_range&) {++bad;}
    try { (void)deep.first_failure(0,1,[](long long){return false;}); }
    catch(const std::invalid_argument&) {++bad;}
    assert(deep.cut(0,1));
    try { (void)deep.fold(0,2); } catch(const std::invalid_argument&) {++bad;}
    assert(bad==4);
}
