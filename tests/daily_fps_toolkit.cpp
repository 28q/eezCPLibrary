#include "../daily/fps/CountingSeries.hpp"
#include "../daily/fps/OnlineSeries.hpp"
#include <cassert>
#include <random>
#include <limits>

using namespace eez::daily::fps998;
using P=Series;
using U=std::uint64_t;

static std::mt19937 rng(517);
static P random_poly(usize n) {
    P a(n);
    for (auto& x:a) x=rng()%17;
    return a;
}
static P naive(const P& a,const P& b,usize n) {
    P c(n);
    for (usize i=0; i<a.size() && i<n; ++i)
        for (usize j=0; j<b.size() && i+j<n; ++j) c[i+j]+=a[i]*b[j];
    return c;
}
template<class Action>
static void invalid(Action action) {
    try { action(); } catch (const std::logic_error&) { return; }
    assert(false);
}
static void basic() {
    P a{1,2,3},b{0,1};
    assert(a.shift(1)==P({6,8,3}));
    assert(a.scale(2)==P({1,4,12}));
    assert(a.substitute_power(2)==P({1,0,2,0,3}));
    assert(a.substitute_power(0)==P{6});
    assert(a.even()==P({1,3}) && a.odd()==P{2});
    assert((a<<3)>>3==a);
    assert(a.pow("0002",5)==a*a);
    assert(a.pow("-0002",30)==a.pow(-2,30));
    assert(a.pow("-18446744073709551616",25)==a.pow(std::numeric_limits<std::int64_t>::min(),25).pow(2,25));
    assert((a*7).pow("998244353",50)==P{7}.pre(50));
    assert(b.pow("998244353",8)==P(8));
    assert(P{}.pow("-0",3)==P({1,0,0}));
    assert(P{}.pow(0,0).empty() && P{}.inv(0).empty());
    assert(!b.sqrt(10) && !P{3}.sqrt(5));
    assert(P{1}.nth(P({1,-1,-1}),9)==55);
    invalid([&]{ b.pow(-1,2); });
    invalid([&]{ a.pow("1x",0); });
    invalid([&]{ a.divmod(P{0}); });
    for (usize n:{1,2,8,16,17,19,33,63,64,65,129,257,521}) {
        auto f=random_poly(n),g=random_poly(n);
        f[0]=1;
        g[0]=0;
        assert(naive(f,f.inv(n),n)==P{1}.pre(n));
        assert(f.log(n).exp(n)==f);
        assert(g.exp(n).log(n)==g);
        assert(f.integral().diff()==f);
        assert(f.pow(3,n)==naive(naive(f,f,n),f,n));
        assert((f/f)==P{1}.pre(n));
        auto sq=naive(g,g,n);
        auto root=sq.sqrt(n);
        assert(root && naive(*root,*root,n)==sq);
        auto q=random_poly(n+2);
        q.back()=2;
        P r=random_poly(n-1);
        r.trim();
        auto h=naive(q,f,q.size()+f.size()-1)+r;
        f.push_back(0);
        auto [quot,rem]=h.divmod(f);
        assert(quot==q && rem==r);
    }
}
static void counting() {
    for (int it=0; it<100; ++it) {
        int s=rng()%81;
        std::vector<int> a(rng()%18),cap(a.size());
        P x(s+1),y=x,z=x;
        x[0]=y[0]=z[0]=1;
        for (usize i=0; i<a.size(); ++i) {
            int w=a[i]=1+rng()%20;
            cap[i]=rng()%6;
            for (int j=s; j>=w; --j) {
                x[j]+=x[j-w];
                for (int k=1; k<=cap[i] && k*w<=j; ++k) y[j]+=y[j-k*w];
            }
            for (int j=w; j<=s; ++j) z[j]+=z[j-w];
        }
        assert(subset_sum_count(a,s)==x);
        a.push_back(0);
        const mint take=rng()%7,skip=rng()%4;
        P weighted(s+1);
        weighted[0]=1;
        for (int v:a) for (int j=s; j>=0; --j)
            weighted[j]=weighted[j]*skip+(j>=v ? weighted[j-v]*take : mint(0));
        assert(weighted_subset_sum_count(a,s,take,skip)==weighted);
        a.pop_back();
        assert(bounded_subset_sum_count(a,cap,s)==y);
        assert(unbounded_subset_sum_count(a,s)==z);
    }
    assert(subset_sum_count(std::vector<int>{0,0,2},2)==P({4,0,4}));
    assert(bounded_subset_sum_count(std::vector<int>{0,1},std::vector<U>{4,~U(0)},3)==P({5,5,5,5}));
    invalid([]{ unbounded_subset_sum_count(std::vector<int>{0},2); });
    P f=random_poly(299);
    f[0]=0;
    assert(inverse_euler_transform(euler_transform(f))==f);
    assert(from_egf(to_egf(f))==f);
    P colors{0,2,0,0,0,0,0};
    assert(cycle(colors)==P({0,2,3,4,6,8,14}));
    assert(seq(colors)==P({1,2,4,8,16,32,64}));
    assert(partition_numbers(10)==P({1,1,2,3,5,7,11,15,22,30,42}));
    constexpr int N=138;
    P first{1},second{1};
    auto bells=bell_numbers(N);
    std::vector<P> a,b;
    for (int k:{0,1,2,3,30,99,138,139}) {
        a.push_back(stirling_first_column(N,k));
        b.push_back(stirling_second_column(N,k));
    }
    for (int n=0; n<=N; ++n) {
        assert(first==stirling_first_row(n));
        assert(second==stirling_second_row(n));
        int j=0;
        for (int k:{0,1,2,3,30,99,138,139}) {
            assert(a[j][n]==first.coeff(k) && b[j][n]==second.coeff(k));
            ++j;
        }
        mint sum=0;
        for (auto x:second) sum+=x;
        assert(sum==bells[n]);
        first=(first<<1)+first*n;
        auto prev=second;
        second=prev<<1;
        for (int k=0; k<=n; ++k) second[k]+=prev[k]*k;
    }
}
static void online() {
    const int n=550;
    P a=random_poly(n),b=random_poly(n);
    a[0]=2;
    b[0]=0;
    OnlineSquare square;
    auto expected_square=naive(a,a,n);
    OnlineInverse inv;
    OnlineExp exp;
    SemiRelaxedConvolution semi(b);
    auto xy=naive(a,b,n);
    P x,y;
    for (int i=0; i<n; ++i) {
        assert(square.push(a[i])==expected_square[i]);
        assert(semi.push(a[i])==xy[i]);
        x.push_back(inv.push(a[i]));
        y.push_back(exp.push(b[i]));
    }
    assert(naive(a,x,n)==P{1}.pre(n));
    assert(naive(y,b.diff(),n-1)==y.diff());
    ConvolutionDP dp(3,n-1);
    std::vector<P> d(3,P(n));
    for (int v=0; v<3; ++v) {
        d[v]=random_poly(n);
        for (int i=0; i<n; ++i) dp.set(v,i,d[v][i]);
    }
    std::vector<P> kernels;
    for (int i=0; i<10; ++i) {
        auto k=random_poly(i*i*7+2);
        k[0]=0;
        kernels.push_back(k);
        dp.add_edge(i%3,(i/3)%3,k);
    }
    for (int t=1; t<n; ++t)
        for (int i=0; i<10; ++i)
            for (int j=1; j<=t; ++j) d[(i/3)%3][t]+=kernels[i].coeff(j)*d[i%3][t-j];
    auto r=dp.solve();
    for (int v=0; v<3; ++v) assert(r[v]==d[v]);
    assert(dp.solve()==r);
    invalid([&]{ dp.add_edge(0,1,{1}); });
}
int main() {
    basic();
    counting();
    online();
}
