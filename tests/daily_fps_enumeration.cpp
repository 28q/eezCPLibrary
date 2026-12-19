#include "../daily/fps/LabeledStructures.hpp"
#include "../daily/fps/SetSeries.hpp"
#include <cassert>
#include <random>
using namespace eez::daily::fps998;
using P=Series;
static P slow_mul(const P& a,const P& b) {
    P c(a.size());
    for (usize s=0; s<a.size(); ++s) {
        c[s]=a[0]*b[s];
        for (usize t=s; t; t=(t-1)&s) c[s]+=a[t]*b[s^t];
    }
    return c;
}
static mint dot(const P& a,const P& b) {
    mint r=0;
    for (usize i=0; i<a.size(); ++i) r+=a[i]*b[i];
    return r;
}
static void subsets() {
    std::mt19937 rng(900145);
    for (usize n=0; n<=9; ++n) {
        usize len=usize(1)<<n;
        P a(len),b(len),poly(18),w(n+1);
        for (auto* f:{&a,&b,&poly,&w}) for (mint& x:*f) x=rng();
        a[0]=0;
        std::vector<P> dp(len,P(n+1));
        dp[0][0]=1;
        P z(len),proj(n+1);
        for (usize s=0; s<len; ++s) {
            for (usize t=s; t; t=(t-1)&s) if (t&(s&-s))
                for (usize j=1; j<=n; ++j) dp[s][j]+=a[t]*dp[s^t][j-1];
            z[s]=dot(dp[s],w);
            proj+=dp[s]*b[s];
        }
        assert(sets::partitions(a,w)==z);
        assert(sets::partition_projection(a,b)==proj);
        assert(sets::partition_profile(a)==dp.back());
        assert(sets::log(sets::exp(a))==a);
        assert(sets::mul(a,b)==slow_mul(a,b));
        for (int c:{0,7}) {
            a[0]=c;
            P unit(len);
            unit[0]=1;
            if (c) assert(slow_mul(a,sets::inv(a))==unit);
            auto p=unit;
            P sum(len),r;
            for (usize k=0; k<poly.size(); ++k) {
                r.push_back(dot(p,b));
                sum+=p*poly[k];
                if (k==0 || k==4 || k==12) assert(sets::pow(a,k)==p);
                p=slow_mul(p,a);
            }
            assert(sets::compose(poly,a)==sum);
            assert(sets::power_projection(a,b,poly.size())==r);
        }
    }
    try { sets::inv({1,2,3}); assert(false); } catch (const std::invalid_argument&) {}
    try { sets::exp({1}); assert(false); } catch (const std::invalid_argument&) {}
}
static void labeled() {
    assert(labeled_dags(7)==P({1,1,3,25,543,29281,3781503,1138779265}));
    assert(connected_graphs(6)==P({0,1,1,4,38,728,26704}));
    assert(connected_graphs(4,0)==P({0,1,0,0,0}));
    assert(connected_graphs(3,2)[3]==20);
    P weights(101,1);
    weights[0]=0;
    assert(assemblies(weights)==bell_numbers(100));
    assert(components(assemblies(weights))==weights);
    auto perm=permutations_by_cycle_weight(weights);
    auto maps=functional_graphs(100,weights);
    auto graphs=assemblies(connected_graphs(100));
    mint fact=1;
    for (usize i=0; i<=100; ++i) {
        if (i) fact*=i;
        assert(perm[i]==fact);
        assert(maps[i]==mint(i).pow(i));
        assert(graphs[i]==mint(2).pow(i*(i+1)/2-i));
        if (i>=2) {
            assert(degree_weighted_trees(i,weights)==mint(i).pow(i-2));
            assert(trees_by_leaves(i).eval(1)==mint(i).pow(i-2));
            if (i>=3) assert(trees_by_leaves(i)[2]*2==fact);
        }
    }
    for (usize n:{0,1,2,7,15,63,95}) assert(assembly_profile(weights,n)==stirling_second_row(n));
    assert(permutations_by_cycle_weight({0,0,1,1,1,1})==P({1,0,1,2,9,44}));
    assert(functional_graphs(4,{0,1})==P({1,1,3,16,125}));
    assert(trees_by_leaves(1)==P({1,0}));
    assert(trees_by_leaves(4)==P({0,0,12,4,0}));
    assert(degree_weighted_trees(6,{0,1,1})==360);
}
int main() {
    subsets();
    labeled();
}
