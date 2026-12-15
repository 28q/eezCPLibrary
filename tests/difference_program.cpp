#include "../fast/optimization/DifferenceProgram.hpp"
#include <cassert>
#include <climits>
#include <random>

namespace P=eez::fast::difference_program;
using W=P::Wide;using I=long long;using Edges=std::vector<P::Constraint>;
template<class X> static std::optional<W> primal(const std::vector<I>& c,const Edges& e,const std::vector<X>& x){
    W z=0;
    for(std::size_t i=0;i<c.size();++i)z+=W(c[i])*x[i];
    for(auto [u,v,b,p]:e){
        W d=W(x[v])-x[u]-b;
        if(d>0){if(!p)return {};z+=W(*p)*d;}
    }
    return z;
}
static P::Result verify(const std::vector<I>& c,const Edges& e){
    auto a=P::solve(c,e);
    if(a.status==P::Status::optimal){
        assert(a.x.size()==c.size()&&a.dual.size()==e.size()&&a.cycle.empty()&&a.ray.empty());
        assert(primal(c,e,a.x)==a.objective);
        std::vector<W> net(c.size());W z=0;
        for(std::size_t j=0;j<e.size();++j){
            auto [u,v,b,p]=e[j];I f=a.dual[j];
            assert(f>=0&&(!p||f<=*p));
            net[u]+=f;net[v]-=f;z-=W(f)*b;
        }
        for(std::size_t i=0;i<c.size();++i)assert(net[i]==c[i]);
        assert(z==a.objective);
    }else if(a.status==P::Status::infeasible){
        assert(a.x.empty()&&!a.cycle.empty());
        W b=0;
        for(std::size_t j=0;j<a.cycle.size();++j){
            auto& x=e[a.cycle[j]];auto& y=e[a.cycle[(j+1)%a.cycle.size()]];
            assert(!x.penalty&&x.to==y.from);
            b+=x.bound;
        }
        assert(b<0);
    }else{
        assert(a.x.size()==c.size()&&a.ray.size()==c.size()&&primal(c,e,a.x));
        Edges homogeneous=e;
        for(auto& z:homogeneous)z.bound=0;
        auto rate=primal(c,homogeneous,a.ray);
        assert(rate&&*rate<0);
    }
    return a;
}
template<class E,class C> static void rejects(C f){try{f();}catch(const E&){return;}assert(false);}
int main(){
    std::mt19937 rng(882197);
    for(int t=0;t<750;++t){
        int n=1+int(rng()%6);std::vector<I> c(n);
        Edges e;
        for(int i=1;i<n;++i){
            c[i]=int(rng()%17)-8;c[0]-=c[i];
            e.push_back({0,i,2});e.push_back({i,0,2});
        }
        for(int j=0;j<9;++j){
            int u=int(rng()%n),v=int(rng()%n),b=int(rng()%7)-3;
            e.push_back({u,v,b,j%3==0?std::nullopt:std::optional<I>(rng()%9)});
        }
        std::optional<W> best;std::vector<I> x(n);
        auto dfs=[&](auto&& self,int i)->void{
            if(i==n){auto a=primal(c,e,x);if(a&&(!best||*a<*best))best=a;return;}
            for(int v=-2;v<=2;++v){x[i]=v;self(self,i+1);}
        };
        dfs(dfs,1);
        auto a=verify(c,e);
        if(best)assert(a.status==P::Status::optimal&&a.objective==*best);
        else assert(a.status==P::Status::infeasible);
    }
    assert(verify({},{}).status==P::Status::optimal);
    assert(verify({1},{}).status==P::Status::unbounded);
    assert(verify({0},{{0,0,-1}}).status==P::Status::infeasible);
    assert(verify({1,-1},{{0,1,5,0}}).status==P::Status::unbounded);
    assert(verify({1,-1},{{0,1,7}}).objective==-7);
    assert(verify({0},{{0,0,-LLONG_MAX,0}}).objective==0);
    rejects<std::invalid_argument>([]{P::solve({0},{{0,0,0,-1}});});
    rejects<std::out_of_range>([]{P::solve({0},{{1,0,0,0}});});
    rejects<std::overflow_error>([]{P::solve({LLONG_MIN},{});});
    rejects<std::overflow_error>([]{P::solve({1,-1},{{0,1,LLONG_MAX,2}});});
}
