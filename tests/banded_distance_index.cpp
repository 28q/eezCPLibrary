#include "../fast/graph/BandedDistanceIndex.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <vector>

// An independent exact nonnegative two-word sum for Floyd--Warshall.
// Small oracle graphs ensure the high word never exceeds the number of vertices.
struct Wide {
    std::uint64_t hi=0,lo=0;
    auto operator<=>(const Wide&) const=default;
};
static Wide plus(Wide a,Wide b) {
    auto l=a.lo+b.lo; return {a.hi+b.hi+(l<a.lo),l};
}
using Optional=std::optional<Wide>;
using Index=eez::fast::BandedDistanceIndex;
using Arc=Index::Arc;
constexpr auto imax=std::numeric_limits<std::int64_t>::max();

template<class Err,class Fn> static void rejects(Fn f) {
    bool ok=false;try { f(); }catch(const Err&){ok=true;} assert(ok);
}
static void check(int n,const std::vector<Arc>& e,int cap) {
    Index idx(n,e,cap);
    int actual=0;
    std::vector<std::vector<Optional>> d(n,std::vector<Optional>(n));
    for(int i=0;i<n;++i) d[i][i]=Wide{};
    for(auto [u,v,w]:e) {
        Wide cost{0,static_cast<std::uint64_t>(w)};
        if(!d[u][v] || cost<*d[u][v]) d[u][v]=cost;
        actual=std::max(actual,u<v?v-u:u-v);
    }
    assert(idx.bandwidth()==actual);
    for(int k=0;k<n;++k) for(int i=0;i<n;++i) for(int j=0;j<n;++j)
        if(d[i][k] && d[k][j]) {
            Wide via=plus(*d[i][k],*d[k][j]);
            if(!d[i][j] || via<*d[i][j]) d[i][j]=via;
        }
    for(int i=0;i<n;++i) for(int j=0;j<n;++j) {
        if(!d[i][j]) assert(!idx.distance(i,j));
        else if(d[i][j]->hi || d[i][j]->lo>static_cast<std::uint64_t>(imax))
            rejects<std::overflow_error>([&]{idx.distance(i,j);});
        else assert(idx.distance(i,j)==static_cast<std::int64_t>(d[i][j]->lo));
    }
}
int main() {
    check(0,{},0); check(3,{{1,1,0},{2,2,imax}},0);
    check(6,{{0,1,imax},{1,2,0},{2,3,imax},{3,4,imax},{4,5,1}},1);
    // Ancestor detour is cheaper than the path inside the left child.
    check(9,{{0,2,17},{0,1,0},{1,3,0},{3,2,0},{2,0,9}},2);
    // Overflowing route must not mask a shorter representable alternative.
    check(5,{{0,1,imax},{1,2,imax},{0,2,imax},{2,3,1},{0,3,7},{3,4,0},{4,3,0}},4);
    rejects<std::invalid_argument>([]{Index g(-1,{},0);});
    rejects<std::invalid_argument>([]{Index g(1,{},-1);});
    rejects<std::out_of_range>([]{Index g(2,std::vector<Arc>{{0,3,0}},1);});
    rejects<std::invalid_argument>([]{Index g(2,std::vector<Arc>{{0,1,-1}},1);});
    rejects<std::invalid_argument>([]{Index g(4,std::vector<Arc>{{0,3,0}},2);});
    const std::vector<Arc> edge{{0,1,0}};
    Index one(2,edge,999);
    assert(one.bandwidth()==1 && one.table_bytes()>0);
    assert(Index(2,edge,1,one.table_bytes()).distance(0,1)==0);
    rejects<std::length_error>([&]{Index g(2,edge,1,one.table_bytes()-1);});
    rejects<std::out_of_range>([&]{one.distance(-1,0);});
    rejects<std::out_of_range>([&]{one.distance(0,2);});
    assert(Index(1200,{},1000,0).table_bytes()==0);
    std::mt19937 gen(3421751);
    for(int t=0;t<600;++t) {
        int n=1+static_cast<int>(gen()%17),b=static_cast<int>(gen()%n);
        std::vector<Arc> e;
        for(int k=static_cast<int>(gen()%(4*n+1));k--;) {
            const int u=static_cast<int>(gen()%n);
            const int lo=std::max(0,u-b),hi=std::min(n-1,u+b);
            const int v=lo+static_cast<int>(gen()%(hi-lo+1));
            const auto w=gen()%9==0?imax-static_cast<int>(gen()%5):static_cast<int>(gen()%25);
            e.push_back({u,v,w});
            if(!(gen()%5)) e.push_back({u,v,0});
        }
        check(n,e,b);
    }
    std::vector<Arc> many;
    for(int w=100000;w>=0;--w) many.push_back({0,1,w});
    check(3,many,1);
    const int n=30000;std::vector<Arc> path;
    for(int i=1;i<n;++i) {path.push_back({i-1,i,1});path.push_back({i,i-1,2});}
    const Index g(n,path,1);
    for(int i=0;i<n;i+=13) {assert(g.distance(0,i)==i);assert(g.distance(i,0)==2*i);}
}
