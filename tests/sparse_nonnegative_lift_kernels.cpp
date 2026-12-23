// Independent scalar oracle for the numeric transforms and the deterministic
// final-exponent moment probe. Neither oracle calls a transform from the library.
#include "fast/convolution/SparseNonnegativeConvolution.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <vector>

namespace {
using namespace eez::fast;
namespace detail=eez::fast::sparse_nonnegative_detail;
using U=std::uint64_t;
using W=__uint128_t;
using S=std::size_t;
using T=SparseNonnegativeTerm;
using C=std::vector<U>;
using V=std::vector<T>;
const U umax=std::numeric_limits<U>::max();
std::size_t calls=0, bins=0;
C direct(const C& a,const C& b,S m) {
    std::vector<W> sums(m);
    for(S i=0;i<a.size();++i)for(S j=0;j<b.size();++j)sums[(i+j)%m]+=W(a[i])*b[j];
    C c(m);for(S i=0;i<m;++i){assert(sums[i]<=umax);c[i]=U(sums[i]);}
    return c;
}
void check(detail::LiftConvolve& c,const C& a,const C& b) {
    const auto d=direct(a,b,a.size()+b.size()-1);
    assert(d==c(a,b));++calls;bins+=d.size();
    if(a.size()==b.size()&&std::has_single_bit(a.size())){
        const auto f=direct(a,b,a.size());assert(f==c.cyclic(a,b));++calls;bins+=f.size();
    }
}
void numeric() {
    std::mt19937_64 rng(34908510315ULL);detail::LiftConvolve c;
    const U p0=998244353, p01=p0*754974721ULL;
    const std::vector<U> targets{0,1,2,p0-1,p0,p0+1,p01-1,p01,p01+1,umax-1,umax};
    // Grow and shrink the active transform across AVX threshold and cache levels.
    for(S n:{S(1),S(2),S(8),S(16),S(64),S(4),S(128),S(16),S(1),S(32)}){
        for(U target:targets){
            C a(n),b(n);a[rng()%n]=target;b[rng()%n]=1;check(c,a,b);check(c,b,a);
        }
    }
    // Dense weights, false zero FFT residues, and maximum admissible total
    // mass=(2^32-1)(2^32+1). True coefficients may require all three primes.
    for(int k=0;k<600;++k){
        const S n=1+rng()%70,m=k%3?1+rng()%70:n;C a(n),b(m);
        U sa=0,sb=0;for(U& x:a){x=(k%5==0?rng()%2:rng()%731);sa+=x;}
        for(U& x:b){x=(k%5==0?rng()%2:rng()%727);sb+=x;}
        if(k%4==0){a[rng()%n]+=0xffffffffULL-sa;b[rng()%m]+=0x100000001ULL-sb;}
        else if(k%4==1)a[rng()%n]+=p0;
        check(c,a,b);
    }
}
void unresolved_tail_and_guard() {
    namespace d=eez::fast::sparse_lift_detail;
    V a,b,got;
    constexpr U m=1163; // first odd width for a 1024-element candidate set
    for(U i=0;i<17;++i)a.push_back({i,i+1});
    a.push_back({m,998244353});
    for(U i=0;i<17;i+=2)b.push_back({i,2*i+1});
    std::vector<U> candidates;for(U i=0;i<1007;++i)candidates.push_back(i);
    for(U i=0;i<17;++i)candidates.push_back(m+i);
    // 17 unresolved pairs (i,m+i); many have zero, others very large values.
    std::vector<U> expected_values(m+17);for(auto x:a)for(auto y:b)
        expected_values[x.exponent+y.exponent]+=x.coefficient*y.coefficient;
    V want;for(U i=0;i<expected_values.size();++i)if(expected_values[i])want.push_back({i,expected_values[i]});
    detail::LiftConvolve engine;unsigned transforms=0;
    auto conv=[&](const C& x,const C& y){++transforms;return engine(x,y);};
    assert(d::bucket_level(a,b,candidates,conv,got) && transforms==1 && got==want); ++calls;bins+=candidates.size();
    // A 64-bit field's multiplicative order is not the full exponent domain.
    // Force distinct nodes separated by its order; also check exact-mass and
    // full-width-index cutoffs, with duplicate input terms and zero candidates.
    constexpr U prime=0xffffffff00000001ULL;
    auto compare=[&](const V& x,const V& y,V answer,std::vector<U> extra){
        for(auto t:answer)extra.push_back(t.exponent);
        std::sort(extra.begin(),extra.end());extra.erase(std::unique(extra.begin(),extra.end()),extra.end());
        assert(d::interpolate(x,y,extra)==answer);++calls;bins+=extra.size();
    };
    compare({{0,2},{0,3},{prime-1,7}},{{0,1}},{{0,5},{prime-1,7}},{1,prime,umax});
    compare({{1,2},{1,prime-2}},{{0,1}},{{1,prime}},{0,3,9,101,257});
    compare({{0,umax-4},{umax-1,4}},{{1,1}},{{1,umax-4},{umax,4}},{0,prime-1,prime});
    compare({{umax-255,17},{umax-128,3}},{{7,11}},{{umax-248,187},{umax-121,33}},{umax-249,umax-247,umax});
}

void moments() {
    constexpr U stride=1000000007;constexpr S n=2200;
    std::mt19937_64 rng(1381873);V a,b;U sa=0,sb=0;
    for(S i=0;i<n;i++){
        const U wa=1+rng()%9,wb=1+rng()%11;sa+=wa;sb+=wb;
        a.push_back({i*stride+(i%2),wa});b.push_back({i*stride+(i%3==2?4u:0u),wb});
    }
    a[n/2].coefficient+=0xffffffffULL-sa;b[n/3].coefficient+=0x100000001ULL-sb;
    sa=0xffffffffULL;sb=0x100000001ULL;
    std::vector<W> grid((2*n-1)*6);
    for(S i=0;i<n;i++)for(S j=0;j<n;j++)
        grid[(i+j)*6+i%2+(j%3==2?4:0)]+=W(a[i].coefficient)*b[j].coefficient;
    V expected;
    for(S i=0;i<grid.size();++i)if(grid[i])expected.push_back({(i/6)*stride+i%6,U(grid[i])});
    SparseNonnegativeResult r;
    const auto st=detail::lift_moment_probe(a,b,sa,sb,expected.size(),r);
    assert(st==SparseNonnegativeStatus::exact && r.support_moment_sketches>0 && r.terms==expected);
    SparseNonnegativeResult limited;
    assert(detail::lift_moment_probe(a,b,sa,sb,expected.size()-1,limited)==SparseNonnegativeStatus::output_limit);
    assert(limited.terms.empty());
    SparseNonnegativeOptions opt;opt.method=SparseNonnegativeMethod::deterministic;
    opt.max_output=expected.size();assert(sparse_nonnegative_convolution(a,b,opt).terms==expected);
    opt.max_output=expected.size()-1;
    const auto capped=sparse_nonnegative_convolution(a,b,opt);
    assert(capped.status==SparseNonnegativeStatus::output_limit && capped.terms.empty());
    bins+=expected.size();calls+=4;
    // All final exponents collide under the three chosen first-width tables.
    // Failure to certify must return work_limit, without partial output.
    const S len=std::bit_ceil(8*(2*n-1));
    const U common=std::lcm(std::lcm(U(len/2-1),U(3*(len/8)-1)),U(7*(len/16)-1));
    for(S i=0;i<n;i++){a[i].exponent=common*i+i%2;b[i].exponent=common*i+i%3;}
    SparseNonnegativeResult rejected;
    assert(detail::lift_moment_probe(a,b,sa,sb,SIZE_MAX,rejected)==SparseNonnegativeStatus::work_limit);
    assert(rejected.terms.empty() && rejected.support_moment_sketches>0);++calls;
}
// Neither the no-carry packing nor the three fixed probes can decode this
// oblique grid. Verify the *public* continuation, not only an internal status.
void full_lifting_after_unresolved_probes() {
    constexpr S side=46; // 2*side^2-1 must exceed the probe threshold (4096).
    const S len=std::bit_ceil(8*(2*side*side-1));
    const U stride=std::lcm(std::lcm(U(len/2-1),U(3*(len/8)-1)),U(7*(len/16)-1));
    V a,b,expected;
    for(S i=0;i<side;i++)for(S j=0;j<side;j++) {
        const U base=(283*i+167*j)*stride;
        a.push_back({base+(i+3*j)%2,1+(29*i+19*j)%41});
        b.push_back({base+3*((i+j/3)%2),1+(13*i+17*j)%23});
    }
    // For this fixture the high/low pair is an injective 5-wide encoding.
    // No candidate-recovery code or production interpolation is used.
    C dense(5*(2*(side-1)*(283+167)+1));
    for(auto x:a)for(auto y:b){
        const U e=x.exponent+y.exponent;
        dense[5*(e/stride)+e%stride]+=x.coefficient*y.coefficient;
    }
    for(S k=0;k<dense.size();k++)if(dense[k])expected.push_back({stride*(k/5)+k%5,dense[k]});
    SparseNonnegativeOptions cfg;cfg.method=SparseNonnegativeMethod::deterministic;
    const auto got=sparse_nonnegative_convolution(a,b,cfg);
    assert(got.status==SparseNonnegativeStatus::exact && got.terms==expected);
    assert(got.support_moment_sketches==3 && got.support_bucket_levels+got.support_interpolations>0);
    ++calls;bins+=dense.size();
}
} // namespace
int main(){numeric();moments();unresolved_tail_and_guard();full_lifting_after_unresolved_probes();std::cout<<"kernel/moment comparisons: "<<calls<<", bins: "<<bins<<'\n';}
