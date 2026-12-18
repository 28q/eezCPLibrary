#include "../daily/tree/DynamicTreeDistanceMoments.hpp"
#include "../daily/math/ModInt.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>
using namespace eez::daily;

int main() {
    using I=std::int64_t;
    using F=ModInt<101>;
    std::mt19937 gen(926451);
    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};
    for(int it=0;it<2200;++it) {
        const int n=1+r(34);
        std::vector<std::pair<int,int>> edges;
        std::vector<std::vector<int>> g(n);
        std::vector<I> w(n);
        std::vector<F> init(n);
        for(int i=0;i<n;++i) {
            if(i && r(5)) {
                int p=r(i);
                edges.emplace_back(i,p);g[i].push_back(p);g[p].push_back(i);
            }
            w[i]=r(45)-22;init[i]=F(w[i]);
        }
        DynamicTreeDistanceMoments<I> plain(n,edges,w);
        DynamicTreeDistanceMoments<F> mod(n,edges,init);
        for(int update=0;update<35;++update) {
            const int i=r(n);
            const I delta=r(81)-40;
            if(r(2)) {
                plain.add_weight(i,delta);mod.add_weight(i,F(delta));w[i]+=delta;
            } else {
                plain.set_weight(i,delta);mod.set_weight(i,F(delta));w[i]=delta;
            }
            assert(plain.weight(i)==w[i] && mod.weight(i)==F(w[i]));
            for(int trial=0;trial<3;++trial) {
                const int src=r(n);
                std::vector<int> dist(n,-1),q{src};dist[src]=0;
                I mass=0,first=0,second=0;
                for(std::size_t j=0;j<q.size();++j) {
                    const int u=q[j],d=dist[u];
                    mass+=w[u];first+=w[u]*d;second+=w[u]*d*d;
                    for(int v:g[u]) if(dist[v]<0) {dist[v]=d+1;q.push_back(v);}
                }
                const auto a=plain.query(src);
                const auto b=mod.query(src);
                assert(a.weight==mass && a.distance==first && a.squared_distance==second);
                assert(b.weight==F(mass) && b.distance==F(first) && b.squared_distance==F(second));
            }
        }
    }
    constexpr I n=120000;
    std::vector<I> mass(n,1);
    std::vector<std::pair<int,int>> chain;
    for(int i=0;i+1<n;++i) chain.emplace_back(i,i+1);
    DynamicTreeDistanceMoments<I> line(n,chain,mass);
    line.set_weight(n-1,-2);
    const auto a=line.query(0);
    assert(a.weight==n-3 && a.distance==n*(n-1)/2-3*(n-1));
    assert(a.squared_distance==n*(n-1)*(2*n-1)/6-3*(n-1)*(n-1));
    DynamicTreeDistanceMoments<I> zero(1,{});
    assert(zero.query(0).weight==0);
    try { (void)zero.query(1);assert(false); }
    catch(const std::out_of_range&) {}
}
