#include "../fast/dp/WidthDAG.hpp"
#include <cassert>
#include <numeric>
#include <random>

using eez::fast::WidthDAG;

struct Mod {
    using value_type=int;
    int mod;
    int zero()const{return 0;}
    int one()const{return 1;}
    int add(int a,int b)const{return (a+b)%mod;}
    int mul(int a,int b)const{return (a*b)%mod;}
    int weight(std::mt19937& rng)const{return rng()%mod;}
};
struct Max {
    using value_type=long long;
    long long zero()const{return -(1LL<<55);}
    long long one()const{return 0;}
    long long add(long long a,long long b)const{return std::max(a,b);}
    long long mul(long long a,long long b)const{return a==zero()||b==zero()?zero():a+b;}
    long long weight(std::mt19937& rng)const{return int(rng()%61)-30;}
};
struct Relation {
    using value_type=unsigned char;
    using T=value_type;
    T zero()const{return 0;}
    T one()const{return 9;}
    T add(T a,T b)const{return a|b;}
    T mul(T a,T b)const{
        T z=0;
        for(int i=0;i<2;++i)for(int k=0;k<2;++k)if((a>>(2*i+k))&1)
            for(int j=0;j<2;++j)if((b>>(2*k+j))&1)z|=1<<(2*i+j);
        return z;
    }
    T weight(std::mt19937& rng)const{return rng()%16;}
};

template<class S>
void compare(S op) {
    using T=typename S::value_type;
    using G=WidthDAG<S>;
    using E=typename G::Edge;
    std::mt19937 rng(976413);
    for(int trial=0;trial<500;++trial) {
        const int n=1+rng()%9;
        std::vector<E> edges;
        std::vector<std::vector<bool>> fill(n,std::vector<bool>(n));
        for(int u=0;u<n;++u)for(int v=u+1;v<n;++v)
            if(rng()%(trial%5+2)==0) {
                fill[u][v]=fill[v][u]=true;
                edges.push_back({u,v,op.weight(rng)});
            }
        std::shuffle(edges.begin(),edges.end(),rng);
        std::vector<int> order(n);
        std::iota(order.begin(),order.end(),0);
        std::shuffle(order.begin(),order.end(),rng);
        auto oracle_order=order;
        int width=0;
        // Directly form the cliques in a boolean adjacency matrix.
        for(int u:order) {
            std::vector<int> later;
            for(int v=0;v<n;++v)if(fill[u][v])later.push_back(v);
            width=std::max(width,static_cast<int>(later.size()));
            for(int v:later) {
                fill[u][v]=fill[v][u]=false;
                for(int w:later)if(v!=w)fill[v][w]=true;
            }
        }
        G graph(n,edges,oracle_order,op,width);
        assert(graph.width()==width);
        if(width) {
            try {G bad(n,edges,order,op,width-1);assert(false);}
            catch(const std::length_error&) {}
        }
        std::vector<bool> enabled(n,true);
        std::vector<std::vector<int>> adjacency(n);
        for(int j=0;j<int(edges.size());++j)adjacency[edges[j].from].push_back(j);
        auto check=[&] {
            for(int u=0;u<n;++u) {
                std::vector<T> path(n,op.zero());
                if(enabled[u])path[u]=op.one();
                for(int v=u;v<n;++v)if(enabled[v])
                    for(int j:adjacency[v]) {
                        const auto e=edges[j];
                        if(enabled[e.to])path[e.to]=op.add(path[e.to],op.mul(path[v],e.weight));
                    }
                for(int v=0;v<n;++v)assert(graph.path(u,v)==path[v]);
            }
        };
        check();
        for(int q=0;q<35;++q){
            if(edges.empty() || rng()%3==0) {
                const int i=rng()%n;
                enabled[i]=rng()%2;
                graph.set_enabled(i,enabled[i]);
            } else {
                const int e=rng()%edges.size();
                const T w=q%5?op.weight(rng):op.zero();
                edges[e].weight=w;
                graph.set_edge(e,w);
            }
            check();
        }
    }
}

int main() {
    compare(Mod{31});
    compare(Max{});
    compare(Relation{});
    WidthDAG<Mod> empty(0,{}, {},Mod{17},0);
    assert(empty.width()==0);
    using G=WidthDAG<Max>;
    const int n=85000;
    std::vector<int> order(n);
    std::iota(order.begin(),order.end(),0);
    std::vector<G::Edge> chain;
    for(int i=1;i<n;++i)chain.push_back({i-1,i,1});
    G g(n,chain,order,Max{},1);
    assert(g.path(0,n-1)==n-1);
    g.set_edge(n/2,4);
    assert(g.path(0,n-1)==n+2);
    g.set_enabled(n/2,false);
    assert(g.path(0,n-1)==Max{}.zero());
    assert(g.path(n/2,n/2)==Max{}.zero());
    g.set_enabled(n/2,true);
    assert(g.path(0,n-1)==n+2);

    auto invalid=[](auto fn){try{fn();}catch(const std::invalid_argument&){return;}assert(false);};
    auto range=[](auto fn){try{fn();}catch(const std::out_of_range&){return;}assert(false);};
    invalid([]{G g(-1,{}, {},Max());});
    invalid([]{G g(2,{}, {0,1},Max(),-1);});
    invalid([]{G g(2,{}, {0},Max());});
    invalid([]{G g(2,{}, {0,0},Max());});
    invalid([]{G g(2,{}, {0,2},Max());});
    invalid([]{G g(2,{{1,0,2}}, {0,1},Max());});
    invalid([]{G g(2,{{1,1,2}}, {0,1},Max());});
    invalid([]{G g(2,{{0,1,2},{0,1,1}}, {0,1},Max());});
    range([]{G g(2,{{0,2,2}}, {0,1},Max());});
    range([&]{g.set_enabled(-1,false);});
    range([&]{g.set_edge(n-1,4);});
    range([&]{g.path(0,n);});
    range([&]{empty.path(0,0);});
}
