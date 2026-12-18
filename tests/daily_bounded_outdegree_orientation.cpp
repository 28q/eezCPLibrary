#include "../daily/graph/BoundedOutdegreeOrientation.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <random>
#include <utility>
#include <vector>
using namespace eez::daily;

int main() {
    std::mt19937 gen(581082);
    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};
    for(int it=0;it<3500;++it) {
        const int n=1+r(8),m=r(12);
        std::vector<std::pair<int,int>> edges;
        std::vector<EdgeOrientation> fixed;
        for(int i=0;i<m;++i) {
            edges.emplace_back(r(n),r(n));
            const int role=r(5);
            fixed.push_back(role<3?EdgeOrientation::Free:role==3?EdgeOrientation::Forward:EdgeOrientation::Backward);
        }
        std::vector<int> upper(n);
        for(int& u:upper) u=r(5);
        auto degree=[&](const auto& rev) {
            std::vector<int> d(n);
            for(int i=0;i<m;++i) {
                auto [a,b]=edges[i];
                const bool bit=rev[i];
                if(fixed[i]!=EdgeOrientation::Free && bit!=(fixed[i]==EdgeOrientation::Backward))
                    return std::vector<int>{};
                ++d[bit?b:a];
            }
            return d;
        };
        auto fits=[](const std::vector<int>& x,const std::vector<int>& cap) {
            if(x.size()!=cap.size()) return false;
            for(std::size_t i=0;i<x.size();++i) if(x[i]>cap[i]) return false;
            return true;
        };
        bool feasible=false;
        int optimum=m;
        for(unsigned mask=0;mask<(1U<<m);++mask) {
            std::vector<bool> rev(m);
            for(int i=0;i<m;++i) rev[i]=(mask>>i&1U)!=0;
            const auto d=degree(rev);
            if(d.empty()) continue;
            feasible|=fits(d,upper);
            optimum=std::min(optimum,*std::max_element(d.begin(),d.end()));
        }
        auto certificate=[&](const std::vector<int>& cert,const std::vector<int>& cap) {
            std::vector<bool> inside(n);
            int capacity=0,required=0;
            for(int u:cert) {assert(!inside.at(u));inside[u]=true;capacity+=cap[u];}
            for(int i=0;i<m;++i) {
                auto [u,v]=edges[i];
                if(inside[u] && inside[v]) ++required;
                else if(fixed[i]==EdgeOrientation::Forward && inside[u]) ++required;
                else if(fixed[i]==EdgeOrientation::Backward && inside[v]) ++required;
            }
            assert(required>capacity);
        };
        const BoundedOutdegreeOrientation solver(n,edges,fixed);
        const auto bounded=solver.orient(upper);
        assert(bounded.feasible==feasible);
        if(bounded.feasible) {
            assert(fits(degree(bounded.reversed),upper) && bounded.obstruction.empty());
        } else certificate(bounded.obstruction,upper);
        const auto minmax=solver.minimize_maximum();
        assert(minmax.maximum_outdegree==optimum);
        assert(fits(degree(minmax.reversed),std::vector<int>(n,optimum)));
        if(optimum) certificate(minmax.obstruction_below,std::vector<int>(n,optimum-1));
    }
    constexpr int n=140000;
    std::vector<std::pair<int,int>> edges;
    for(int i=0;i+1<n;++i) edges.emplace_back(i,i+1);
    const auto result=BoundedOutdegreeOrientation(n,edges).minimize_maximum();
    assert(result.maximum_outdegree==1 && result.reversed.size()==edges.size());
    assert(!BoundedOutdegreeOrientation(0,{}).minimize_maximum().maximum_outdegree);
}
