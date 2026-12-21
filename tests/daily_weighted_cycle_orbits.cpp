// Local brute-force oracle: enumerate colored words; no generating functions or inversion.
#include "../daily/fps/WeightedCycleOrbits.hpp"
#include "../daily/math/NecklaceBraceletCount.hpp"
#include <algorithm>
#include <cassert>
#include <random>
#include <set>

using namespace eez::daily::fps998;
using Word=std::vector<int>;
static Word canonical(Word w) {
    Word best=w;
    for (usize k=1;k<w.size();++k) {
        std::rotate(w.begin(),w.begin()+1,w.end());
        best=std::min(best,w);
    }
    return best;
}
static bool primitive(const Word& w) {
    for (usize p=1;p<w.size();++p) if (w.size()%p==0) {
        bool eq=true;
        for (usize k=p;k<w.size();++k) if (w[k]!=w[k-p]) { eq=false; break; }
        if (eq) return false;
    }
    return true;
}
static void check(const std::vector<int>& weights,usize n) {
    using S=std::vector<std::set<Word>>;
    std::array<S,4> seen{S(n),S(n),S(n),S(n)};
    Word w;
    auto gen=[&](auto&& self,usize t)->void {
        if (!w.empty()) {
            const auto rot=canonical(w);
            auto rev=w;
            std::reverse(rev.begin(),rev.end());
            const auto di=std::min(rot,canonical(rev));
            seen[0][t].insert(rot);
            seen[1][t].insert(di);
            if (primitive(w)) { seen[2][t].insert(rot); seen[3][t].insert(di); }
        }
        for (usize c=0;c<weights.size();++c) {
            const usize u=t+weights[c];
            if (u>=n) continue;
            w.push_back(int(c)); self(self,u); w.pop_back();
        }
    };
    gen(gen,0);
    Series a(n); for (int x:weights) if (usize(x)<n) a[x]+=1;
    auto [r,d,pr,pd]=weighted_cycle_orbits(a);
    std::array<const Series*,4> out{&r,&d,&pr,&pd};
    for (usize k=0;k<4;++k) {
        assert(out[k]->size()==n);
        for (usize i=0;i<n;++i) assert((*out[k])[i]==mint(seen[k][i].size()));
    }
}
// Burnside over actual permutations of bead positions. For each permutation cycle,
// one color is chosen; DP adds (cycle length) * (its weight) to the total.
static void check_dense() {
    constexpr int n=70;
    Series a(n),rot(n),brace(n);
    for (int w=2;w<=36;++w) a[w]=1+w%4;
    for (int l=1;2*l<n;++l) {
        Series rotations(n),reflections(n);
        for (int reflect=0;reflect<2;++reflect) for (int shift=0;shift<l;++shift) {
            std::vector<bool> seen(l);
            Series dp(n); dp[0]=1;
            for (int i=0;i<l;++i) if (!seen[i]) {
                int v=i,k=0;
                do { seen[v]=true; ++k; v=(shift+(reflect?l-v:v))%l; } while(!seen[v]);
                Series next(n);
                for(int t=0;t<n;++t) if(dp[t]!=0)
                    for(int w=2;w<=36&&t+k*w<n;++w) next[t+k*w]+=dp[t]*a[w];
                dp=std::move(next);
            }
            (reflect?reflections:rotations)+=dp;
        }
        rot+=rotations/mint(l);
        brace+=(rotations+reflections)/mint(2*l);
    }
    auto x=weighted_cycle_orbits(a);
    assert(x.necklaces==rot&&x.bracelets==brace);
}
int main() {
    check_dense();
    for (usize n:{0,1,2,7,10}) check({},n);
    for (auto w:std::vector<Word>{ {1},{2},{1,1},{1,2,2},{1,2,3},{2,2,2},{1,1,1} })
        check(w,11);
    std::mt19937 rng(14008);
    for (int trial=0;trial<90;++trial) {
        Word w(1+rng()%4);
        for (auto& x:w) x=int(1+rng()%5);
        check(w,2+rng()%8);
    }
    // One fixed bead weight reduces to the independent scalar Burnside implementation.
    for (usize weight:{1,2,7}) {
        constexpr usize n=2049;
        Series a(n); a[weight]=5;
        auto b=weighted_cycle_orbits(a);
        for (usize i=1;i<n;++i) {
            if (i%weight) { assert(b.necklaces[i]==0&&b.bracelets[i]==0); continue; }
            auto x=eez::daily::necklace_bracelet_count(i/weight,mint(5),[](mint x,std::uint64_t d){return x*mint(d).inv();});
            assert(b.necklaces[i]==x.rotation_orbits&&b.bracelets[i]==x.dihedral_orbits);
        }
    }
    bool threw=false;
    try { weighted_cycle_orbits(Series{1,0,1}); } catch(const std::invalid_argument&) { threw=true; }
    assert(threw);
}
