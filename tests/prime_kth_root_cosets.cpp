#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <vector>
#include "../daily/math/PrimeKthRootCosets.hpp"

using Solver=eez::daily::PrimeKthRootCosets;
using U=Solver::Word;
using W=__uint128_t;

U powm(U x,U k,U p) {
    U r=1;
    for(int bit=63;bit>=0;--bit) {
        r=U(W(r)*r%p);
        if ((k>>bit)&1) r=U(W(r)*x%p);
    }
    return r;
}

int main() {
    int queries=0;
    for(U p=2;p<=120;++p) {
        bool prime=true;
        for(U d=2;d*d<=p;++d) if(p%d==0) prime=false;
        if(!prime) continue;
        const Solver solver(p);
        for(U k=0;k<2*p+3;++k) {
            std::vector<std::vector<U>> want(p);
            for(U x=0;x<p;++x) want[powm(x,k,p)].push_back(x);
            for(U a=0;a<p;++a,++queries) {
                const auto got=solver.roots(k,a+p);
                assert(bool(got)==!want[a].empty());
                if (!got) continue;
                assert(got->all_residues()==(k==0));
                assert(got->count()==want[a].size() && !got->at(got->count()));
                assert(got->at(0)==got->representative());
                std::vector<U> actual;
                for(U i=0;i<got->count();++i) actual.push_back(*got->at(i));
                std::sort(actual.begin(),actual.end());
                assert(actual==want[a]);
            }
        }
    }
    constexpr U max=std::numeric_limits<U>::max();
    std::mt19937_64 rng(6361);
    for(U p : {U(998244353),U(9223372036737335297ULL),U(18446744073709551557ULL)}) {
        const Solver plan(p);
        const auto all=plan.roots(0,1);
        assert(all && all->all_residues() && all->count()==p && all->at(p-1)==p-1);
        assert(!all->at(p) && !plan.roots(0,2));
        assert(plan.roots(max,0)->at(0)==0);
        for(int i=0;i<300;++i) {
            const U k=(i%2 ? rng() : U(1)<<(i%63))|U(i%3==0);
            const U x=1+rng()%(p-1), a=powm(x,k,p);
            const auto roots=plan.roots(k,a);
            assert(roots && !roots->all_residues());
            const U d=std::gcd(k,p-1);
            assert(roots->count()==d && powm(roots->step(),d,p)==1);
            for(U j : {U(0),d/2,d-1}) assert(powm(*roots->at(j),k,p)==a);
        }
    }

    // A mixed component with a prime digit wider than 2^30.
    constexpr U ell=2147483423, p=18446740208239187717ULL;
    const Solver large(p);
    const auto root=large.roots(ell,powm(max%p,ell,p));
    assert(root && root->count()==ell && root->step()!=1 && powm(root->step(),ell,p)==1);
    assert(powm(*root->at(ell-1),ell,p)==powm(max%p,ell,p));
    for(U bad : {U(0),U(1),U(4),max}) {
        try { (void)Solver(bad); assert(false); }
        catch(const std::invalid_argument&) {}
    }
    std::cout<<queries<<" complete small cosets and 901 planted wide queries\n";
}
