#include "../fast/optimization/WeightedMatroidIntersection.hpp"
#include <cassert>
#include <numeric>
#include <random>

using namespace eez::fast::matroid;
using Wide=__int128_t;
using Edges=std::vector<std::pair<int,int>>;

struct Partition {
    const std::vector<int>& class_of;
    const std::vector<int>& limit;
    bool independent(const std::vector<int>& set)const {
        auto rem=limit;
        for(int x:set)if(--rem[class_of[x]]<0)return false;
        return true;
    }
    std::vector<Exchange> operator()(const std::vector<int>& set,int n)const{
        auto rem=limit;
        std::vector<std::vector<int>> group(limit.size());
        std::vector<unsigned char> used(n);
        for(int x:set){--rem[class_of[x]];used[x]=1;group[class_of[x]].push_back(x);}
        std::vector<Exchange> table(n);
        for(int x=0;x<n;++x)if(!used[x]){
            const int c=class_of[x];
            if(rem[c])table[x].addable=true;
            else table[x].remove=group[c];
        }
        return table;
    }
};

struct Graphic {
    int vertices;
    const Edges& edges;
    bool independent(const std::vector<int>& set)const{
        std::vector<int> link(vertices);
        std::iota(link.begin(),link.end(),0);
        auto root=[&](int x){while(link[x]!=x)x=link[x];return x;};
        for(int e:set){
            auto [a,b]=edges[e];
            a=root(a); b=root(b);
            if(a==b)return false;
            link[a]=b;
        }
        return true;
    }
    std::vector<Exchange> operator()(const std::vector<int>& set,int n)const{
        std::vector<unsigned char> used(n);
        std::vector<std::vector<std::pair<int,int>>> adj(vertices);
        for(int e:set){auto [a,b]=edges[e];adj[a].emplace_back(b,e);adj[b].emplace_back(a,e);used[e]=1;}
        std::vector<int> comp(vertices,-1),parent(vertices,-1),depth(vertices),edge(vertices);
        for(int i=0;i<vertices;++i)if(comp[i]<0){
            std::vector<int> stack{i};
            comp[i]=i;
            while(!stack.empty()){
                int u=stack.back();stack.pop_back();
                for(auto [v,e]:adj[u])if(comp[v]<0){
                    comp[v]=i;parent[v]=u;depth[v]=depth[u]+1;edge[v]=e;stack.push_back(v);
                }
            }
        }
        std::vector<Exchange> table(n);
        for(int x=0;x<n;++x)if(!used[x]){
            auto [a,b]=edges[x];
            auto& row=table[x];
            if(comp[a]!=comp[b])row.addable=true;
            else while(a!=b){
                if(depth[a]<depth[b])std::swap(a,b);
                row.remove.push_back(edge[a]);
                a=parent[a];
            }
        }
        return table;
    }
};

template<class A,class B>
void validate(const std::vector<long long>& w,A a,B b,int cap,bool do_adapter){
    const int n=w.size();
    const Wide bad=-(Wide(1)<<120);
    std::vector<Wide> expect(std::min(n,cap)+1,bad);
    for(int mask=0;mask<(1<<n);++mask){
        std::vector<int> set;
        Wide value=0;
        for(int i=0;i<n;++i)if((mask>>i)&1){set.push_back(i);value+=w[i];}
        if(set.size()<expect.size()&&a.independent(set)&&b.independent(set))
            expect[set.size()]=std::max(expect[set.size()],value);
    }
    while(expect.back()==bad)expect.pop_back();
    auto compare=[&](const auto& got){
        assert(got.size()==expect.size());
        for(std::size_t i=0;i<got.size();++i){
            const auto& [value,set]=got[i];
            assert(set.size()==i&&value==expect[i]);
            assert(std::is_sorted(set.begin(),set.end())&&std::adjacent_find(set.begin(),set.end())==set.end());
            Wide score=0;
            for(int j:set){assert(0<=j&&j<n);score+=w[j];}
            assert(score==value&&a.independent(set)&&b.independent(set));
        }
    };
    compare(weighted_intersection(w,a,b,cap));
    compare(weighted_intersection(w,b,a,cap));
    if(do_adapter)compare(weighted_intersection(w,from_independent([&](const auto& p){return a.independent(p);}),
                                                    from_independent([&](const auto& p){return b.independent(p);}),cap));
}

void test(){
    const std::vector<int> a{0,1,1},b{0,0,1},c{1,1};
    for(int i=0;i<10;++i)validate({0,0,0},Partition{a,c},Partition{b,c},i,true);
    const long long low=std::numeric_limits<long long>::min(),high=std::numeric_limits<long long>::max();
    const Edges edges{{0,1},{0,1},{1,2},{2,2},{2,3},{1,3}};
    const std::vector<int> cls{0,1,1,0,2,2},lim{3,2,1};
    validate({low,low,high,high,high,high},Partition{cls,lim},Graphic{4,edges},8,true);
    validate({low,low,low,low,low,low},Partition{cls,lim},Graphic{4,edges},8,true);

    std::mt19937 rng(884105);
    for(int i=0;i<2100;++i){
        const int n=rng()%12,vertices=1+rng()%7;
        std::vector<long long> w(n);
        std::vector<int> x(n),y(n),px(1+rng()%6),py(1+rng()%6);
        Edges g(n),h(n);
        for(int& q:px)q=rng()%4;
        for(int& q:py)q=rng()%4;
        for(int j=0;j<n;++j){
            w[j]=i%5?static_cast<long long>(rng()%21)-10:0;
            if(i%11==0)w[j]=(rng()%2)?low:high;
            x[j]=rng()%px.size();y[j]=rng()%py.size();
            g[j]={rng()%vertices,rng()%vertices};h[j]={rng()%vertices,rng()%vertices};
        }
        const int cap=(i%3==0)?rng()%(n+1):n;
        if(i%3==0)validate(w,Partition{x,px},Partition{y,py},cap,i%2==0);
        if(i%3==1)validate(w,Partition{x,px},Graphic{vertices,g},cap,i%2==0);
        if(i%3==2)validate(w,Graphic{vertices,g},Graphic{vertices,h},cap,i%2==0);
    }
    auto bad=[](const auto&,int n){return std::vector<Exchange>(n?0:1);};
    auto good=from_independent([](const auto&){return true;});
    try{weighted_intersection({0},bad,good);assert(false);}catch(const std::invalid_argument&){}
    try{weighted_intersection({0},good,good,-1);assert(false);}catch(const std::invalid_argument&){}
    assert(weighted_intersection({},bad,bad).size()==1);
    assert(weighted_intersection({0},bad,bad,0).size()==1);
    try{good({0,0},1);assert(false);}catch(const std::invalid_argument&){}
    try{good({},-1);assert(false);}catch(const std::invalid_argument&){}
    auto wrong=[](const std::vector<int>& set,int n){
        std::vector<Exchange> table(n);
        if(set.empty())table[0].addable=true;
        else table[1].remove.push_back(1);
        return table;
    };
    try{weighted_intersection({0,-1},wrong,good);assert(false);}catch(const std::invalid_argument&){}
}

int main() { test(); }
