#include "../daily/tree/TreeDistanceConvolution.hpp"

#include <array>
#include <cassert>
#include <queue>
#include <random>

using Edges=std::vector<std::pair<int,int>>;
using eez::daily::tree_distance_convolution;
template<class T> static std::vector<T> slow(std::span<const T> a,std::span<const T> b) {
    std::vector<T> c(a.size()+b.size()-1);
    for(std::size_t i=0;i<a.size();++i) for(std::size_t j=0;j<b.size();++j)
        c[i+j]=c[i+j]+a[i]*b[j];
    return c;
}
struct Mat {
    std::array<long long,4> x{};
    friend Mat operator+(Mat a,Mat b) {
        for(int i=0;i<4;++i) a.x[i]+=b.x[i];
        return a;
    }
    friend Mat operator-(Mat a,Mat b) {
        for(int i=0;i<4;++i) a.x[i]-=b.x[i];
        return a;
    }
    friend Mat operator*(Mat a,Mat b) {
        Mat c;
        for(int i=0;i<2;++i) for(int j=0;j<2;++j) for(int k=0;k<2;++k)
            c.x[2*i+j]+=a.x[2*i+k]*b.x[2*k+j];
        return c;
    }
    friend bool operator==(Mat,Mat)=default;
};
template<class T> static void test(const Edges& edges,const std::vector<T>& a,const std::vector<T>& b) {
    int n=int(a.size());
    auto got=tree_distance_convolution<T>(edges,a,b,T{},slow<T>);
    std::vector<std::vector<int>> g(n);
    for(auto [u,v]:edges) {g[u].push_back(v);g[v].push_back(u);}
    std::vector<T> expect(n);
    for(int u=0;u<n;++u) {
        std::vector<int> d(n,-1);
        std::queue<int> q;
        q.push(u);d[u]=0;
        while(!q.empty()) {
            int v=q.front();q.pop();
            expect[d[v]]=expect[d[v]]+a[u]*b[v];
            for(int w:g[v]) if(d[w]<0) {d[w]=d[v]+1;q.push(w);}
        }
    }
    assert(got==expect);
}
int main() {
    std::mt19937 rng(396117);
    for(int t=0;t<2700;++t) {
        const int n=rng()%100;
        Edges e;
        for(int v=1;v<n;++v) e.emplace_back(rng()%v,v);
        std::vector<long long> a(n),b(n);
        for(auto& x:a) x=int(rng()%101)-50;
        for(auto& x:b) x=int(rng()%121)-60;
        test(e,a,b);
        if(t%12==0) {
            std::vector<Mat> x(n),y(n);
            for(auto& m:x) for(auto& z:m.x) z=int(rng()%9)-4;
            for(auto& m:y) for(auto& z:m.x) z=int(rng()%13)-6;
            test(e,x,y);
        }
    }
    {
        Edges path;
        for(int i=1;i<400;++i) path.emplace_back(i-1,i);
        std::vector<long long> a(400),b(400);
        a[0]=900000000000LL; a[1]=-700000000000LL;
        b[398]=-3; b[399]=2;
        test(path,a,b);
    }
    const int n=200000;
    Edges star;
    for(int i=1;i<n;++i) star.emplace_back(0,i);
    std::vector<long long> a(n,1),b(n,1);
    auto c=tree_distance_convolution<long long>(star,a,b,0,slow<long long>);
    assert(c[0]==n && c[1]==2LL*(n-1) && c[2]==1LL*(n-1)*(n-2));
    assert(std::all_of(c.begin()+3,c.end(),[](long long x){return x==0;}));
    bool rejected=false;
    try { tree_distance_convolution<long long>(Edges{{0,1},{0,1}},std::vector<long long>(3),
            std::vector<long long>(3),0,slow<long long>); }
    catch(const std::invalid_argument&) {rejected=true;}
    assert(rejected);
    rejected=false;
    try { tree_distance_convolution<long long>({},std::vector<long long>(1),
            std::vector<long long>(2),0,slow<long long>); }
    catch(const std::invalid_argument&) {rejected=true;}
    assert(rejected);
}
