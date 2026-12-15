#include "../fast/geometry/Delaunay2.hpp"
#include <cassert>
#include <random>
using D=eez::fast::Delaunay2;
using P=D::Point;
using E=D::Edge;
using I=std::int64_t;
I dist(P p,P q){I x=I(p.x)-q.x,y=I(p.y)-q.y;return x*x+y*y;}
auto key(E a){return std::tuple{a.squared,a.u,a.v};}
struct DSU{
 std::vector<int> p;explicit DSU(int n):p(n,-1){}
 int root(int a){while(p[a]>=0){if(p[p[a]]>=0)p[a]=p[p[a]];a=p[a];}return a;}
 bool join(int a,int b){a=root(a);b=root(b);if(a==b)return false;if(p[a]>p[b])std::swap(a,b);p[a]+=p[b];p[b]=a;return true;}
};
std::vector<E> kruskal(std::vector<E> e,int n){
 std::sort(e.begin(),e.end(),[](E a,E b){return key(a)<key(b);});
 DSU d(n);std::vector<E> r;
 for(auto x:e)if(d.join(x.u,x.v))r.push_back(x);
 return r;
}
int nn(const std::vector<P>&p,int i){
 I best=INT64_MAX;int j=-1;
 for(int k=0;k<int(p.size());++k)if(k!=i){
  auto x=dist(p[k],p[i]);if(x<best){best=x;j=k;}
 }
 return j;
}
void check(const D::Result&r,const std::vector<P>& p){
 int n=p.size();assert(int(r.representative.size())==n&&int(r.nearest.size())==n);
 for(int i=0;i<n;++i){int x=r.representative[i];assert(0<=x&&x<=i&&!dist(p[x],p[i])&&r.representative[x]==x);}
 auto validate=[&](const std::vector<E>& v,bool reps){
  for(size_t i=0;i<v.size();++i){
   auto [a,b,w]=v[i];assert(0<=a&&a<b&&b<n&&w==dist(p[a],p[b]));
   assert(!i||key(v[i-1])<key(v[i]));
   if(reps)assert(r.representative[a]==a&&r.representative[b]==b);
  }
 };
 validate(r.edges,true);validate(r.mst,false);
 DSU f(n);assert(int(r.mst.size())==std::max(0,n-1));for(auto a:r.mst)assert(f.join(a.u,a.v));
}

void oracle(const std::vector<P>& p) {
    auto r=D::build(p);
    check(r,p);
    std::vector<E> e;
    int n=int(p.size());
    for(int u=0;u<n;++u) {
        assert(r.nearest[u]==nn(p,u));
        int v=0;
        while(dist(p[v],p[u])) ++v;
        assert(r.representative[u]==v);
        for(int j=u+1;j<n;++j) e.push_back({u,j,dist(p[u],p[j])});
    }
    auto k=kruskal(std::move(e),n);
    assert(k.size()==r.mst.size());
    for(std::size_t i=0;i<k.size();++i) assert(key(k[i])==key(r.mst[i]));
}
int main() {
    oracle({});
    oracle({{1,1}});
    oracle({{1,1},{1,1},{1,1}});
    constexpr int m=1000000000;
    oracle({{-m,-m},{m,m},{m,-m},{-m,m},{0,0},{-m,m},{0,m},{0,-m}});
    for(int mask=0;mask<(1<<12);++mask) {
        std::vector<P> p;
        for(int i=0;i<12;++i) if(mask>>i&1) p.push_back({i%4,i/4});
        oracle(p);
    }
    std::mt19937 rng(5186661);
    for(int run=0;run<1500;++run) {
        std::vector<P> p;
        for(int i=0,n=int(rng()%45);i<n;++i) {
            int x=int(rng()%31)-15,y=int(rng()%31)-15;
            if(run%3==0) y=x;
            if(run%3==1) { x*=m/15; y*=m/15; }
            p.push_back({x,y});
        }
        std::shuffle(p.begin(),p.end(),rng);
        oracle(p);
    }
    bool threw=false;
    try { D::build({{m+1,0}}); } catch(const std::out_of_range&) { threw=true; }
    assert(threw);
}
