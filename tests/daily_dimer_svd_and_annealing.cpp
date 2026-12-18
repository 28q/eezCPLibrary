#include "../daily/dp/GridDimerCover.hpp"
#include "../daily/linear-algebra/JacobiSVD.hpp"
#include "../daily/math/ModInt.hpp"
#include "../daily/math/MultipleUnionCounter.hpp"
#include "../daily/optimization/SimulatedAnnealing.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

using namespace eez::daily;
using R=long double;
using L=long long;
using U=std::uint64_t;
using I=std::size_t;
using V=std::vector<R>;
using M=std::vector<V>;

R dot(const V& a,const V& b) {
    return std::inner_product(a.begin(),a.end(),b.begin(),R{0});
}

int main() {
    std::mt19937_64 rng(829481);
    for(int t=0;t<900;++t) {
        const I m=1+rng()%14,n=1+rng()%14,d=std::min(m,n),rank=rng()%(d+1);
        const auto orth=[&](I len) {
            M o(rank,V(len));
            for(I i=0;i<rank;++i) o[i][i]=1;
            for(int step=0;step<25;++step) {
                const auto p=rng()%len,q=rng()%len;
                if(p==q) continue;
                const auto angle=R(rng()%101)/77;
                const auto c=std::cos(angle),s=std::sin(angle);
                for(auto& col:o) {
                    const auto u=col[p],v=col[q];
                    col[p]=c*u-s*v;col[q]=s*u+c*v;
                }
            }
            return o;
        };
        const auto left=orth(m),right=orth(n);
        V singular(rank);
        for(I i=0;i<rank;++i) singular[i]=R(rank-i)/7;
        M a(m,V(n));
        for(I i=0;i<m;++i) for(I j=0;j<n;++j)
            for(I k=0;k<rank;++k) a[i][j]+=left[k][i]*singular[k]*right[k][j];
        const JacobiSVD f(n,a);
        assert(f.converged() && f.rank()==rank);
        for(I k=0;k<rank;++k) assert(std::abs(f.singular_values()[k]-singular[k])<1e-11L);
        for(I i=0;i<m;++i) for(I j=0;j<n;++j) {
            R v=0;
            for(I k=0;k<rank;++k) v+=f.left_vectors()[k][i]*f.singular_values()[k]*f.right_vectors()[k][j];
            assert(std::abs(v-a[i][j])<1e-11L);
        }
        for(I p=0;p<rank;++p) for(I q=0;q<rank;++q) {
            assert(std::abs(dot(f.left_vectors()[p],f.left_vectors()[q])-R(p==q))<1e-11L);
            assert(std::abs(dot(f.right_vectors()[p],f.right_vectors()[q])-R(p==q))<1e-11L);
        }
        V b(m),want(n);
        for(auto& x:b) x=R(int(rng()%17)-8);
        for(I k=0;k<rank;++k) {
            const auto c=dot(left[k],b)/singular[k];
            for(I i=0;i<n;++i) want[i]+=c*right[k][i];
        }
        const auto answer=f.solve_least_squares(b);
        for(I i=0;i<n;++i) assert(std::abs(answer[i]-want[i])<1e-9L);
    }
    {
        const JacobiSVD f(2,{ {1,1},{1,1+1e-9L} });
        const auto v=f.solve_least_squares(V{2,2+1e-9L});
        assert(f.converged() && f.rank()==2 && std::abs(v[0]-1)<1e-7L && std::abs(v[1]-1)<1e-7L);
        JacobiSVDOptions o;o.max_sweeps=0;
        const JacobiSVD g(2,{ {1,1},{0,1} },o);
        assert(!g.converged());
        bool fail=false;
        try { (void)g.solve_least_squares(V{0,0}); } catch(const std::domain_error&) { fail=true; }
        assert(fail);
    }

    for(int t=0;t<1550;++t) {
        const U bound=1+rng()%1000;
        std::vector<U> d(rng()%13);
        for(auto& x:d) x=1+rng()%1300;
        const MultipleUnionCounter<L> c(d,bound);
        U count=0,sum=0;
        for(U x=0;x<=bound;++x) {
            if(x && std::any_of(d.begin(),d.end(),[&](U e){return x%e==0;})) { ++count;sum+=x; }
            assert(c.count_leq(x)==L(count) && c.sum_leq(x)==L(sum));
        }
    }
    {
        constexpr auto max=std::numeric_limits<U>::max();
        using F=ModInt<101>;
        const MultipleUnionCounter<F> all({1,2,5,7},max);
        assert(all.count_leq(max)==F(max) && all.sum_leq(max)==F(max)*F(max/2+1));
        const MultipleUnionCounter<F> high({max-6,max-5},max);
        assert(high.count_leq(max)==F(2) && high.sum_leq(max)==F(max-6)+F(max-5));
        bool fail=false;
        try { (void)MultipleUnionCounter<L>({2,3},100,1); } catch(const std::length_error&) { fail=true; }
        assert(fail);
    }

    for(int t=0;t<1500;++t) {
        using F=ModInt<8>;
        using P=GridDimerPlacement;
        const I h=1+rng()%5,w=1+rng()%5;
        std::vector<std::string> grid(h,std::string(w,'.'));
        U used=0;
        for(I i=0;i<h;++i) for(I j=0;j<w;++j) if(rng()%5==0) {
            grid[i][j]='#';used|=U{1}<<(i*w+j);
        }
        const int variant=static_cast<int>(rng()%8);
        const auto weight=[&](I i,I j,P p) {
            if(p==P::Monomer && variant%2) return F(0);
            return F((i+1)*(j+2)+variant+static_cast<int>(p));
        };
        const auto brute=[&](auto&& self,U mask)->F {
            if(mask==(U{1}<<(h*w))-1) return F(1);
            const auto v=static_cast<I>(std::countr_zero(~mask)), i=v/w,j=v%w;
            mask|=U{1}<<v;
            const auto single=weight(i,j,P::Monomer);
            F r=0;
            if(single!=F(0)) r=r+single*self(self,mask);
            if(j+1<w && !(mask&(U{1}<<(v+1)))) r=r+weight(i,j,P::Horizontal)*self(self,mask|(U{1}<<(v+1)));
            if(i+1<h && !(mask&(U{1}<<(v+w)))) r=r+weight(i,j,P::Vertical)*self(self,mask|(U{1}<<(v+w)));
            return r;
        };
        assert(weighted_grid_dimer_cover<F>(grid,weight)==brute(brute,used));
    }
    {
        using F=ModInt<1000000007>;
        F a=1,b=1;
        for(I n=1;n<=1000;++n) {
            assert(count_domino_tilings<F>(std::vector<std::string>(n,".."))==b);
            const auto next=a+b;a=b;b=next;
        }
    }

    {
        auto initial=[](I r,auto&){return int(r)*17-91;};
        auto score=[](int x){return -(x-23)*(x-23);};
        auto propose=[](int,auto& rng0)->std::optional<int>{ return (rng0()&1)?1:-1; };
        auto candidate=[&](int x,int delta,R){return score(x+delta);};
        auto apply=[](int& x,int delta){x+=delta;};
        SimulatedAnnealingOptions o;
        o.restarts=5;o.iterations=500;o.hot=15;o.cold=0.001L;
        const auto a=simulated_annealing(initial,score,propose,candidate,apply,o);
        const auto b=simulated_annealing(initial,score,propose,candidate,apply,o);
        assert(a.best==23 && a.score==0 && a.attempted==2500 && a.accepted==b.accepted);
    }
    {
        auto make=[](I,auto&){return 0;};
        auto score=[](int x){return x;};
        auto propose=[](int,auto&)->std::optional<int>{return -1;};
        auto after=[](int x,int d,R){return x+d;};
        auto apply=[](int& x,int d){x+=d;};
        SimulatedAnnealingOptions o;
        o.iterations=1;o.hot=o.cold=1e30L;
        const auto r=simulated_annealing(make,score,propose,after,apply,o);
        assert(r.accepted==1 && r.best==0 && r.score==0);
        o.hot=o.cold=0;
        assert(simulated_annealing(make,score,propose,after,apply,o).accepted==0);
        o.maximize=false;
        assert(simulated_annealing(make,score,propose,after,apply,o).best==-1);
    }
}
