#include "../daily/math/OnlineWeightedCovariance.hpp"
#include <array>
#include <cassert>
#include <limits>
#include <random>
#include <vector>

using namespace eez::daily;
using R=long double;

static bool close(R a,R b,R rel=5e-12L) {
    return std::abs(a-b)<=rel*std::max({1.L,std::abs(a),std::abs(b)});
}

int main() {
    std::mt19937 rng(758861);
    for (int z=0;z<3300;++z) {
        const unsigned n=2+rng()%100;
        std::vector<std::array<R,3>> observations;
        OnlineWeightedCovariance direct,left,right,batches[5];
        R w=0,w2=0,mx=0,my=0;
        const R tx=z%3==0?1e10L:0,ty=z%5==0?-1e10L:0;
        for (unsigned i=0;i<n;++i) {
            const R x=(int(rng()%2001)-1000)/4.L;
            const R y=(int(rng()%1401)-700)/4.L+x/2;
            const R weight=(1+rng()%48)/4.L;
            observations.push_back({x,y,weight});
            direct.add(tx+x,ty+y,weight);
            (i%2?left:right).add(tx+x,ty+y,weight);
            batches[i%5].add(tx+x,ty+y,weight);
            w+=weight;
            w2+=weight*weight;
            mx+=weight*x;
            my+=weight*y;
        }
        mx/=w;
        my/=w;
        R sx=0,sy=0,c=0;
        for (const auto& [x,y,ww]:observations) {
            sx+=ww*(x-mx)*(x-mx);
            sy+=ww*(y-my)*(y-my);
            c+=ww*(x-mx)*(y-my);
        }
        left.merge(right);
        batches[4].merge(batches[0]);
        batches[1].merge(batches[2]);
        batches[1].merge(batches[3]);
        batches[1].merge(batches[4]);
        const auto tol=(tx||ty)?2e-7L:5e-12L;
        for (const auto* result:{&direct,&left,&batches[1]}) {
            assert(result->total_weight()==w);
            assert(result->mean()&&close(result->mean()->first-tx,mx,tol)&&close(result->mean()->second-ty,my,tol));
            const auto m=result->population(),u=result->reliability_unbiased();
            assert(m&&u);
            assert(close(m->variance_x,sx/w,tol)&&close(m->variance_y,sy/w,tol)&&close(m->covariance,c/w,tol));
            const R den=w-w2/w;
            assert(close(u->variance_x,sx/den,tol)&&close(u->variance_y,sy/den,tol)&&close(u->covariance,c/den,tol));
            assert(result->correlation()&&close(*result->correlation(),c/std::sqrt(sx*sy),tol));
        }
    }
    OnlineWeightedCovariance empty,one;
    empty.add(12,34,0);
    assert(!empty.mean()&&!empty.population()&&!empty.correlation()&&!empty.reliability_unbiased());
    one.add(7,19,2);
    assert(one.mean()->first==7&&one.population()->variance_x==0&&!one.reliability_unbiased());
    one.merge(one);
    assert(one.total_weight()==4&&one.reliability_unbiased()->variance_x==0&&!one.correlation());
    OnlineWeightedCovariance tiny;
    tiny.add(0,0,1);
    tiny.add(3,4,1e-23L); // W - sum(w_i^2)/W computed naively would round to zero.
    assert(close(tiny.reliability_unbiased()->variance_x,4.5L));
    assert(close(tiny.reliability_unbiased()->covariance,6));
    const auto max=std::numeric_limits<R>::max();
    OnlineWeightedCovariance large;
    large.add(4,7,max);
    try { large.merge(large);assert(false); }
    catch (const std::overflow_error&) {}
    assert(large.total_weight()==max&&large.mean()->first==4&&large.population()->variance_x==0);
    OnlineWeightedCovariance excessive;
    excessive.add(0,0);
    try { excessive.add(max,max);assert(false); }
    catch (const std::overflow_error&) {}
    assert(excessive.total_weight()==1&&excessive.mean()->first==0);
    try { empty.add(0,0,-1);assert(false); }
    catch (const std::invalid_argument&) {}
}
