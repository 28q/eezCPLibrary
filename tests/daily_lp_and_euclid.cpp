#include "../daily/math/BoundedCompositionCounts.hpp"
#include "../daily/math/EisensteinEuclid.hpp"
#include "../daily/math/ModInt.hpp"
#include "../daily/optimization/IsotonicL2.hpp"
#include "../daily/optimization/SimplexLinearProgram.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <limits>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

using namespace eez::daily;
using R=long double;
using M=std::vector<std::vector<R>>;
using V=std::vector<R>;

int main() {
    std::mt19937 rng(34012);
    const auto dot=[](const V& x,const V& y) {
        return std::inner_product(x.begin(),x.end(),y.begin(),R{0});
    };
    using Status=LinearProgramStatus;
    for(int t=0;t<3000;++t) {
        M a{ {1,0},{0,1} };
        V b{R(1+rng()%12),R(1+rng()%12)};
        for(unsigned j=0;j<rng()%10;++j) {
            a.push_back({R(int(rng()%17)-8),R(int(rng()%17)-8)});
            b.push_back(R(int(rng()%39)-17));
        }
        const V c{R(int(rng()%19)-9),R(int(rng()%19)-9)};
        const auto got=simplex_linear_program(a,b,c);
        a.push_back({-1,0});b.push_back(0);
        a.push_back({0,-1});b.push_back(0);
        auto want=-std::numeric_limits<R>::infinity();
        for(std::size_t i=0;i<a.size();++i) for(auto j=i+1;j<a.size();++j) {
            const auto det=a[i][0]*a[j][1]-a[i][1]*a[j][0];
            if(det==0) continue;
            const V x{(b[i]*a[j][1]-b[j]*a[i][1])/det,(a[i][0]*b[j]-a[j][0]*b[i])/det};
            bool ok=true;
            for(std::size_t k=0;k<a.size();++k) if(dot(a[k],x)>b[k]+1e-15L) ok=false;
            if(ok) want=std::max(want,dot(x,c));
        }
        if(std::isfinite(want)) {
            assert(got.status==Status::Optimal && std::abs(got.value-want)<1e-9L);
            for(std::size_t i=0;i<a.size();++i) assert(dot(a[i],got.x)<=b[i]+1e-8L);
            assert(std::abs(dot(c,got.x)-got.value)<1e-8L);
        } else assert(got.status==Status::Infeasible);
    }
    for(int t=0;t<800;++t) {
        M a{{-1,0},{1,-1},{0,-1}};
        V b{-R(1+rng()%20),R(int(rng()%31)-15),-R(1+rng()%20)};
        V c{R(int(rng()%7)-3),8};
        const auto got=simplex_linear_program(a,b,c);
        assert(got.status==Status::Unbounded && dot(c,got.ray)>0);
        for(std::size_t i=0;i<b.size();++i) {
            assert(dot(a[i],got.x)<=b[i]+1e-10L);
            assert(dot(a[i],got.ray)<=1e-10L);
        }
    }
    {
        const auto r=simplex_linear_program({ {0.5L,-5.5L,-2.5L,9}, {0.5L,-1.5L,-0.5L,1}, {1,0,0,0} },
                                           {0,0,1},{10,-57,-9,-24});
        assert(r.status==Status::Optimal && std::abs(r.value-1)<1e-10L);
        assert(simplex_linear_program({ {1} },{1},{1},1e-12L,0).status==Status::NumericalLimit);
        assert(simplex_linear_program({ {0} },{-1e-20L},{0}).status==Status::Infeasible);
        const auto large=simplex_linear_program({ {1} },{1e30L},{2});
        assert(large.status==Status::Optimal && large.value==2e30L);
        assert(simplex_linear_program({}, {}, {1}).status==Status::Unbounded);
        assert(simplex_linear_program({}, {}, {}).status==Status::Optimal);
    }
    for(int t=0;t<1700;++t) {
        const std::size_t n=1+rng()%11;
        V a(n),w(n);
        for(auto& x:a) x=int(rng()%21)-10;
        for(auto& x:w) x=1+rng()%13;
        for(const bool up:{false,true}) {
            const auto fit=isotonic_l2(a,w,up);
            auto want=std::numeric_limits<R>::infinity();
            for(std::size_t mask=0;mask<(std::size_t{1}<<(n-1));++mask) {
                R v=0,prev=0;
                bool ok=true;
                for(std::size_t i=0,j=0;j<n;) {
                    R sum=0,weight=0;
                    do { sum+=a[j]*w[j];weight+=w[j];++j; } while(j<n && !((mask>>(j-1))&1));
                    const auto avg=sum/weight;
                    if(i && (up?prev>avg:prev<avg)) ok=false;
                    prev=avg;
                    for(;i<j;++i) v+=w[i]*(a[i]-avg)*(a[i]-avg);
                }
                if(ok) want=std::min(want,v);
            }
            R cost=0;
            for(std::size_t j=0;j<n;++j) {
                if(j) assert(up?fit.values[j-1]<=fit.values[j]+1e-15L:fit.values[j-1]>=fit.values[j]-1e-15L);
                cost+=w[j]*(a[j]-fit.values[j])*(a[j]-fit.values[j]);
            }
            assert(std::abs(cost-want)<1e-9L);
        }
    }
    for(int t=0;t<2100;++t) {
        const std::size_t n=rng()%8,cap=rng()%22;
        using Bound=std::pair<std::size_t,std::size_t>;
        std::vector<Bound> ranges(n);
        for(auto& [l,r]:ranges) { l=rng()%5;r=l+rng()%4; }
        std::vector<long long> expected(cap+1);
        const auto visit=[&](const auto& self,std::size_t i,std::size_t s)->void {
            if(i==n) { ++expected[s];return; }
            const auto [l,r]=ranges[i];
            for(auto x=l;x<=r && x<=cap-s;++x) self(self,i+1,s+x);
        };
        visit(visit,0,0);
        assert(bounded_composition_counts<long long>(ranges,cap)==expected);
        const auto mod=bounded_composition_counts<ModInt<8>>(ranges,cap);
        for(std::size_t i=0;i<=cap;++i) assert(mod[i]==ModInt<8>(expected[i]));
    }
    {
        const auto max=std::numeric_limits<std::size_t>::max();
        const std::vector<std::pair<std::size_t,std::size_t>> ranges{{max,max},{1,1}};
        assert(bounded_composition_counts<long long>(ranges,10)==std::vector<long long>(11));
    }
    using E=EisensteinInteger<long long>;
    for(int t=0;t<5200;++t) {
        const auto small=[&]{return int(rng()%201)-100;};
        const E a{small(),small()},b{small(),small()};
        if(b!=E{}) {
            const auto [q,r]=eisenstein_divmod(a,b);
            assert(a==q*b+r && r.norm()<b.norm());
            for(int i=-3;i<=3;++i) for(int j=-3;j<=3;++j)
                assert((a-(q+E{i,j})*b).norm()>=r.norm());
        }
        const auto g=eisenstein_extended_gcd(a,b);
        assert(g.gcd==a*g.u+b*g.v);
        assert(g.gcd==eisenstein_gcd(b,a));
        if(g.gcd!=E{}) {
            assert(eisenstein_divmod(a,g.gcd).second==E{});
            assert(eisenstein_divmod(b,g.gcd).second==E{});
            E unit{1,0};
            for(int i=0;i<6;++i) {
                assert(eisenstein_gcd(a*unit,b)==g.gcd);
                unit=unit*E{1,1};
            }
        }
    }
}
