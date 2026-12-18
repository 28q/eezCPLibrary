#include "../daily/convolution/KrawtchoukTransform.hpp"
#include "../daily/convolution/WalshHadamard.hpp"
#include "../daily/dp/SubtractionGameGrundy.hpp"
#include "../daily/linear-algebra/SymmetricInertia.hpp"
#include "../daily/math/AbsorbingMarkovChain.hpp"
#include "../daily/math/ModInt.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <set>
#include <utility>
#include <vector>

using namespace eez::daily;
using I=std::size_t;
using U=std::uint64_t;
using R=long double;
using L=long long;

struct Q {
    L a,b;
    Q(L x=0,L y=1):a(x),b(y) {
        assert(y);
        if(b<0) { a=-a;b=-b; }
        const auto g=std::gcd(a,b);a/=g;b/=g;
    }
    friend bool operator==(Q x,Q y)=default;
    friend bool operator<(Q x,Q y){return x.a*y.b<y.a*x.b;}
    friend Q operator+(Q x,Q y){return {x.a*y.b+y.a*x.b,x.b*y.b};}
    friend Q operator-(Q x,Q y){return {x.a*y.b-y.a*x.b,x.b*y.b};}
    friend Q operator*(Q x,Q y){return {x.a*y.a,x.b*y.b};}
    friend Q operator/(Q x,Q y){return {x.a*y.b,x.b*y.a};}
};

int main() {
    std::mt19937_64 rng(7856837);
    for(int rep=0;rep<600;++rep) {
        std::vector<U> moves;
        for(U m=1;m<=20;++m) if((rng()&7)==0) moves.push_back(m);
        const SubtractionGameGrundy game(moves,3000);
        std::vector<I> want(5200);
        for(I i=0;i<want.size();++i) {
            std::set<I> child;
            for(auto m:moves) if(m<=i) child.insert(want[i-m]);
            while(child.contains(want[i])) ++want[i];
            if(i<game.computed() || game.period()) assert(game.grundy(i)==want[i]);
        }
        if(const auto p=game.period()) {
            const auto [start,length]=*p;
            assert(length>0 && start+length<game.computed()+1);
            for(I i=start+length;i<want.size();++i) assert(want[i]==want[i-length]);
            assert(game.grundy(std::numeric_limits<U>::max())==
                   want[start+(std::numeric_limits<U>::max()-start)%length]);
        }
    }
    {
        const SubtractionGameGrundy g({std::numeric_limits<U>::max()},5);
        assert(!g.period() && g.grundy(4)==0);
        bool bad=false;
        try { (void)g.grundy(5); } catch(const std::out_of_range&) { bad=true; }
        assert(bad);
        const SubtractionGameGrundy h({},1);
        assert(h.period() && h.grundy(std::numeric_limits<U>::max())==0);
    }
    {
        using F=ModInt<8>;
        for(unsigned d=0;d<=13;++d) for(int rep=0;rep<28;++rep) {
            std::vector<F> f(d+1);
            for(auto& x:f) x=F(rng());
            const auto g=krawtchouk_transform<F>(f);
            std::vector<F> explicit_cube(I{1}<<d);
            for(I x=0;x<explicit_cube.size();++x) explicit_cube[x]=f[std::popcount(x)];
            walsh_hadamard(explicit_cube);
            for(I x=0;x<explicit_cube.size();++x) assert(explicit_cube[x]==g[std::popcount(x)]);
        }
    }

    for(int rep=0;rep<1500;++rep) {
        const I n=rng()%7;
        std::vector<std::vector<Q>> a(n,std::vector<Q>(n)),c=a;
        std::vector<L> d(n);
        for(I i=0;i<n;++i){ c[i][i]=1;d[i]=static_cast<L>(rng()%5)-2; }
        if(n>=2) for(int t=0;t<8;++t) {
            const auto i=rng()%n,j=rng()%n;
            if(i==j) continue;
            const auto sign=(rng()&1)?1:-1;
            for(auto& row:c) row[i]=row[i]+Q(sign)*row[j];
        }
        for(I i=0;i<n;++i) for(I j=0;j<n;++j) for(I k=0;k<n;++k)
            a[i][j]=a[i][j]+c[k][i]*Q(d[k])*c[k][j];
        const auto r=symmetric_inertia(a);
        assert(r.positive==static_cast<I>(std::count_if(d.begin(),d.end(),[](L x){return x>0;})));
        assert(r.negative==static_cast<I>(std::count_if(d.begin(),d.end(),[](L x){return x<0;})));
        assert(r.zero==static_cast<I>(std::count(d.begin(),d.end(),0)));
        const auto eval=[&](const std::vector<Q>& x) {
            Q z=0;
            for(I i=0;i<n;++i) for(I j=0;j<n;++j) z=z+x[i]*a[i][j]*x[j];
            return z;
        };
        if(r.positive) assert(Q(0)<eval(r.positive_direction));
        if(r.negative) assert(eval(r.negative_direction)<Q(0));
        if(r.zero) {
            assert(std::any_of(r.kernel_direction.begin(),r.kernel_direction.end(),[](Q x){return x!=Q(0);}));
            for(I i=0;i<n;++i) {
                Q v=0;
                for(I j=0;j<n;++j) v=v+a[i][j]*r.kernel_direction[j];
                assert(v==Q(0));
            }
        }
    }
    {
        const auto r=symmetric_inertia<Q>({ {0,1},{1,0} });
        assert(r.positive==1 && r.negative==1 && r.zero==0);
    }

    for(int rep=0;rep<1600;++rep) {
        const I n=4+rng()%20;
        std::vector<std::vector<MarkovTransition>> graph(n);
        std::vector<R> p(n),h(n);
        std::vector<bool> sure(n);
        const std::vector<I> terminals{n-1,n-3};
        for(auto t:terminals) { p[t]=1;sure[t]=true; }
        for(auto i=n-3;i-- >0;) {
            const R loop=rng()%25;
            graph[i].push_back({i,loop});
            R denom=0,dp=0,dh=0;
            bool all=true;
            for(I j=i+1;j<n;++j) if((rng()&3)==0) {
                const R w=1+rng()%21;
                graph[i].push_back({j,w});
                denom+=w;
                dp+=w*p[j];dh+=w*h[j];all&=sure[j];
            }
            if(!denom) continue;
            p[i]=dp/denom;sure[i]=all;
            h[i]=dh/denom+p[i]*(1+loop/denom);
        }
        const auto got=absorbing_markov_chain(graph,terminals);
        for(I i=0;i<n;++i) {
            assert(std::abs(got[i].probability-p[i])<1e-12L && got[i].almost_sure==sure[i]);
            if(!p[i]) assert(!got[i].conditional_steps);
            else assert(std::abs(*got[i].conditional_steps-h[i]/p[i])<1e-10L);
        }
    }
    for(int rep=0;rep<600;++rep) {
        const R a=1+rng()%11,b=1+rng()%9,c=1+rng()%13,d=1+rng()%15,e=1+rng()%17,f=1+rng()%19;
        const std::vector<std::vector<MarkovTransition>> edges{
            { {1,a},{2,b},{3,c} },{ {0,d},{2,e},{3,f} },{},{ {3,1} }
        };
        const std::vector<I> t{2};
        const auto got=absorbing_markov_chain(edges,t);
        const R A=a/(a+b+c), B=b/(a+b+c), C=d/(d+e+f), D=e/(d+e+f);
        const auto p0=(B+A*D)/(1-A*C),p1=D+C*p0;
        const auto h0=(p0+A*p1)/(1-A*C),h1=p1+C*h0;
        assert(!got[0].almost_sure && !got[1].almost_sure);
        assert(std::abs(got[0].probability-p0)<1e-12L && std::abs(*got[0].conditional_steps-h0/p0)<1e-12L);
        assert(std::abs(got[1].probability-p1)<1e-12L && std::abs(*got[1].conditional_steps-h1/p1)<1e-12L);
    }
    {
        const std::vector<I> t{1};
        const auto got=absorbing_markov_chain({ { {0,1},{1,1e-250L} },{} },t);
        assert(got[0].almost_sure && got[0].probability==1);
        assert(std::abs(*got[0].conditional_steps/1e250L-1)<1e-12L);
        const auto stuck=absorbing_markov_chain({ { {1,2} },{ {0,1} },{} },std::vector<I>{2});
        assert(!stuck[0].conditional_steps && !stuck[1].conditional_steps);
    }
}
