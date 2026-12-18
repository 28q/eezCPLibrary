#include "../daily/graph/IncrementalReachability.hpp"
#include <cassert>
#include <cstdint>
#include <random>
#include <utility>
#include <vector>
using namespace eez::daily;

int main() {
    std::mt19937 rng(726351);
    auto r=[&](unsigned bound){return static_cast<int>(rng()%bound);};
    for(int it=0;it<1450;++it) {
        const int n=1+r(28),m=r(30);
        std::vector<std::pair<int,int>> initial;
        std::vector<std::vector<int>> g(n);
        for(int i=0;i<m;++i) {
            int u=r(n),v=r(n);
            initial.emplace_back(u,v);g[u].push_back(v);
        }
        IncrementalReachability reach(n,initial);
        auto check=[&]() {
            std::uint64_t total=0;
            for(int s=0;s<n;++s) {
                std::vector<int> q{s},targets;
                std::vector<bool> seen(n);
                seen[s]=true;
                for(std::size_t i=0;i<q.size();++i) for(int u:g[q[i]]) if(!seen[u]) {
                    seen[u]=true;q.push_back(u);
                }
                for(int u=0;u<n;++u) {
                    assert(reach.reachable(s,u)==seen[u]);
                    if(seen[u]) targets.push_back(u);
                }
                assert(reach.reachable_vertices(s)==targets);
                assert(reach.reachable_count_from(s)==static_cast<int>(targets.size()));
                total+=targets.size();
            }
            assert(reach.reachable_pairs()==total);
            return total;
        };
        auto previous=check();
        for(int op=0;op<35;++op) {
            const int u=r(n),v=r(n);
            g[u].push_back(v);
            const auto delta=reach.add_edge(u,v),total=check();
            assert(delta==total-previous);previous=total;
        }
    }
    constexpr int n=4097;
    IncrementalReachability chain(n);
    for(int u=n-2;u>=0;--u) assert(chain.add_edge(u,u+1)==static_cast<std::uint64_t>(n-u-1));
    assert(chain.reachable_count_from(64)==n-64);
    assert(chain.add_edge(n-1,0)==std::uint64_t(n)*(n-1)/2);
    assert(chain.reachable_pairs()==std::uint64_t(n)*n);
    assert(chain.add_edge(100,650)==0);
    assert(IncrementalReachability(0).reachable_pairs()==0);
}
