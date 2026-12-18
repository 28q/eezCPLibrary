#include "../daily/graph/CapacitatedStableMatching.hpp"
#include "../daily/graph/DirectedEulerCircuitCount.hpp"
#include "../daily/math/ModInt.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <limits>
#include <numeric>
#include <random>
#include <vector>
using namespace eez::daily;

int main() {
    std::mt19937 gen(135791);
    auto r=[&](unsigned bound) {return static_cast<int>(gen()%bound);};
    for(int it=0;it<2600;++it) {
        const int nr=r(7),nf=r(5),inf=100;
        std::vector<std::vector<int>> residents(nr),facilities(nf);
        std::vector<std::vector<int>> left_rank(nr,std::vector<int>(nf,inf)),
                                      right_rank(nf,std::vector<int>(nr,inf));
        auto list=[&](int n) {
            std::vector<int> out(n);
            std::iota(out.begin(),out.end(),0);
            std::shuffle(out.begin(),out.end(),gen);
            out.resize(r(n+1));
            return out;
        };
        for(int a=0;a<nr;++a) {
            residents[a]=list(nf);
            for(int b=0;b<static_cast<int>(residents[a].size());++b) left_rank[a][residents[a][b]]=b;
        }
        for(int a=0;a<nf;++a) {
            facilities[a]=list(nr);
            for(int b=0;b<static_cast<int>(facilities[a].size());++b) right_rank[a][facilities[a][b]]=b;
        }
        std::vector<std::size_t> cap(nf);
        for(auto& x:cap) x=r(4);
        auto stable=[&](const std::vector<int>& assignment) {
            std::vector<std::size_t> count(nf);
            std::vector<int> worst(nf,-1);
            for(int a=0;a<nr;++a) if(int f=assignment[a];f>=0) {
                if(left_rank[a][f]==inf || right_rank[f][a]==inf || ++count[f]>cap[f]) return false;
                worst[f]=std::max(worst[f],right_rank[f][a]);
            }
            for(int a=0;a<nr;++a) {
                const int current=assignment[a]<0?inf:left_rank[a][assignment[a]];
                for(int f=0;f<nf;++f) if(left_rank[a][f]<current && right_rank[f][a]<inf &&
                    (count[f]<cap[f] || right_rank[f][a]<worst[f])) return false;
            }
            return true;
        };
        const auto got=capacitated_stable_matching(residents,facilities,cap);
        assert(stable(got.resident_match));
        std::vector<int> membership(nr,-1);
        for(int f=0;f<nf;++f) {
            int before=-1;
            assert(got.assigned[f].size()<=cap[f]);
            for(int a:got.assigned[f]) {
                assert(membership[a]==-1 && before<right_rank[f][a]);
                membership[a]=f;before=right_rank[f][a];
            }
        }
        assert(membership==got.resident_match);
        std::vector<int> trial(nr),best(nr,inf);
        auto exhaustive=[&](auto self,int a)->void {
            if(a==nr) {
                if(stable(trial)) for(int i=0;i<nr;++i) {
                    const int p=trial[i]<0?inf:left_rank[i][trial[i]];
                    best[i]=std::min(best[i],p);
                }
                return;
            }
            trial[a]=-1;self(self,a+1);
            for(int f:residents[a]) if(right_rank[f][a]!=inf) {trial[a]=f;self(self,a+1);}
        };
        exhaustive(exhaustive,0);
        for(int a=0;a<nr;++a) {
            const int f=got.resident_match[a];
            assert(best[a]==(f<0?inf:left_rank[a][f]));
        }
    }
    using F=ModInt<998244353>;
    using F2=ModInt<2>;
    for(int it=0;it<2400;++it) {
        const int n=1+r(6),m=r(9);
        std::vector<std::pair<int,int>> e;
        if(it%2 || !m) for(int i=0;i<m;++i) e.emplace_back(r(n),r(n));
        else {
            const int start=r(n);
            int a=start;
            for(int i=0;i<m;++i) {
                const int b=i+1==m?start:r(n);
                e.emplace_back(a,b);a=b;
            }
            std::shuffle(e.begin(),e.end(),gen);
        }
        auto count=[&](auto self,int root,int a,unsigned used)->int {
            if(used==(1U<<m)-1) return a==root;
            int ways=0;
            for(int i=0;i<m;++i) if(!(used>>i&1U) && e[i].first==a)
                ways+=self(self,root,e[i].second,used|(1U<<i));
            return ways;
        };
        const int cyclic=m?count(count,e[0].first,e[0].second,1):1;
        auto actual=count_directed_euler_circuits<F>(n,e);
        auto parity=count_directed_euler_circuits<F2>(n,e);
        assert(actual.exists==(cyclic>0));
        assert(parity.exists==actual.exists);
        assert(actual.cyclic==F(cyclic) && parity.cyclic==F2(cyclic));
        for(int s=0;s<n;++s) {
            const int expect=count(count,s,s,0);
            assert(actual.by_start[s]==F(expect) && parity.by_start[s]==F2(expect));
        }
    }
    assert(count_directed_euler_circuits<F>(0,{}).cyclic==F(1));
    const std::vector<std::vector<int>> prefs{ {0}, {0} }, facilities{ {1,0} };
    const std::vector<std::size_t> enormous{std::numeric_limits<std::size_t>::max()};
    assert(capacitated_stable_matching(prefs,facilities,enormous).assigned[0].size()==2);
}
