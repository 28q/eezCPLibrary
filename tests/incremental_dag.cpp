#include "../fast/dp/IncrementalDAG.hpp"
#include <array>
#include <cassert>
#include <map>
#include <random>
#include <vector>

struct Fold {
    using seed_type = int;
    using weight_type = int;
    using value_type = int;
    using aggregate_type = std::array<int,2>;
    aggregate_type identity() const { return {1,0}; }
    aggregate_type lift(int u,int v,int w,int x) const { return {1+(u+w)%6,(v+x+w)%97}; }
    aggregate_type combine(aggregate_type a,aggregate_type b) const {
        return {a[0]*b[0]%97,(b[0]*a[1]+b[1])%97};
    }
    int finish(int v,int s,aggregate_type a) const {return (v+s*a[0]+a[1])%97;}
};
struct Direct {
    using seed_type = int;
    using weight_type = int;
    using value_type = int;
    template<class Scan> int finish_each(int v,int s,Scan scan) const {
        Fold f;
        auto a=f.identity();
        scan([&](int u,int w,int x){a=f.combine(a,f.lift(u,v,w,x));});
        return f.finish(v,s,a);
    }
};
int main() {
    std::mt19937 r(41202);
    for(int t=0;t<320;++t) {
        const int n=2+int(r()%29);
        std::vector<int> seeds(n);
        for(int& x:seeds)x=int(r()%91);
        eez::fast::IncrementalDAG<Fold> f(seeds,Fold{});
        eez::fast::IncrementalDAG<Direct> d(seeds,Direct{});
        std::vector<std::map<int,int>> e(n);
        for(int j=0;j<300;++j){
            int u=int(r()%(n-1)),v=u+1+int(r()%(n-u-1)),z=int(r()%83);
            switch(r()%7){
            case 0:case 1:
                e[v][u]=z;f.set_edge(u,v,z);d.set_edge(u,v,z);break;
            case 2:{
                bool present=e[v].erase(u);
                assert(f.erase_edge(u,v)==present&&d.erase_edge(u,v)==present);break;}
            case 3:
                f.clear_in(u);d.clear_in(u);e[u].clear();break;
            case 4:
                f.clear_out(u);d.clear_out(u);for(auto& row:e)row.erase(u);break;
            case 5:
                f.clear_incident(v);d.clear_incident(v);e[v].clear();for(auto& row:e)row.erase(v);break;
            case 6:
                seeds[u]=z;f.set_seed(u,z);d.set_seed(u,z);break;
            }
            if(j%5!=0)continue;
            Fold ops;
            std::vector<int> x(n);
            std::vector<Fold::aggregate_type> sums(n);
            int count=0;
            for(int b=0;b<n;++b){
                auto a=ops.identity();
                for(auto [p,w]:e[b]){a=ops.combine(a,ops.lift(p,b,w,x[p]));++count;}
                sums[b]=a;x[b]=ops.finish(b,seeds[b],a);
            }
            assert(f.edge_count()==count&&d.edge_count()==count);
            int b=int(r()%n);
            assert(f.input(b)==sums[b]&&f.dp(b)==x[b]&&d.dp(b)==x[b]);
            auto it=e[b].begin();
            d.for_each_input(b,[&](int p,int w,int y){
                assert(it!=e[b].end()&&it->first==p&&it->second==w&&x[p]==y);++it;
            });
            assert(it==e[b].end());
        }
    }
    eez::fast::IncrementalDAG<Fold> f({1,2},Fold{});
    try{f.set_edge(1,0,1);assert(false);}catch(const std::invalid_argument&){}
    try{(void)f.dp(2);assert(false);}catch(const std::out_of_range&){}
}
