#include "../daily/graph/OutdegreeParityOrientation.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <random>
#include <vector>
using namespace eez::daily;

static void validate(const OutdegreeParityOrientation& x,
    const std::vector<unsigned char>& want,const std::vector<ParityOrientationEdge>& e) {
    const auto n=want.size();
    if(x.feasible) {
        assert(x.reversed.size()==e.size() && x.obstruction.empty());
        std::vector<unsigned char> parity(n);
        for(std::size_t i=0;i<e.size();++i) {
            auto [u,v,f]=e[i];
            assert(f==EdgeOrientation::Free || x.reversed[i]==(f==EdgeOrientation::Backward));
            parity[x.reversed[i]?v:u]^=1;
        }
        assert(parity==want);
    } else {
        assert(!x.obstruction.empty() && x.reversed.empty());
        std::vector<bool> inside(n);
        unsigned parity=0;
        for(int v:x.obstruction) {assert(!inside.at(v));inside[v]=true;parity^=want[v];}
        for(auto [u,v,f]:e) {
            if(f==EdgeOrientation::Free) assert(inside[u]==inside[v]);
            if(inside[f==EdgeOrientation::Backward?v:u]) parity^=1;
        }
        assert(parity==1);
        std::vector<int> q{x.obstruction.front()};
        std::vector<bool> seen(n);seen[q[0]]=true;
        for(std::size_t i=0;i<q.size();++i) for(auto [u,v,f]:e) if(f==EdgeOrientation::Free) {
            if(v==q[i]) std::swap(u,v);
            if(u==q[i] && !seen[v]) {seen[v]=true;q.push_back(v);}
        }
        assert(seen==inside);
    }
}

int main() {
    std::mt19937 rng(814256);
    auto draw=[&](unsigned n){return static_cast<int>(rng()%n);};
    for(int it=0;it<3900;++it) {
        const int n=1+draw(9),m=draw(13);
        std::vector<ParityOrientationEdge> e;
        for(int i=0;i<m;++i) {
            const int u=draw(n),v=draw(n),type=draw(4);
            e.push_back({u,v,type<2?EdgeOrientation::Free:type==2?EdgeOrientation::Forward:EdgeOrientation::Backward});
        }
        std::vector<unsigned char> want(n);
        if(it%2) for(auto& b:want) b=draw(2);
        else for(auto [u,v,f]:e)
            want[f==EdgeOrientation::Backward || (f==EdgeOrientation::Free && draw(2))?v:u]^=1;
        bool exists=false;
        for(unsigned s=0;s<(1U<<m) && !exists;++s) {
            std::vector<unsigned char> parity(n);
            bool valid=true;
            for(int i=0;i<m;++i) {
                const bool rev=s>>i&1U;auto [u,v,f]=e[i];
                if(f!=EdgeOrientation::Free && rev!=(f==EdgeOrientation::Backward)) {valid=false;break;}
                parity[rev?v:u]^=1;
            }
            exists=valid && parity==want;
        }
        const auto x=orient_outdegree_parity(want,e);
        assert(x.feasible==exists);
        validate(x,want,e);
    }
    // Public samples of AtCoder AGC035 B (0-based conversion).
    const std::vector<ParityOrientationEdge> s1{ {0,1}, {1,2}, {2,3}, {3,0} };
    const std::vector<ParityOrientationEdge> s2{ {0,1}, {1,2}, {2,3}, {1,4}, {3,4} };
    const auto a=orient_even_outdegree(4,s1),b=orient_even_outdegree(5,s2);
    assert(a.feasible && !b.feasible);
    validate(a,std::vector<unsigned char>(4),s1);
    validate(b,std::vector<unsigned char>(5),s2);
    std::vector<ParityOrientationEdge> deep;
    for(int i=0;i<180000;++i) deep.push_back({i,i+1});
    const auto chain=orient_even_outdegree(180001,deep);
    assert(chain.feasible);
    validate(chain,std::vector<unsigned char>(180001),deep);
}
