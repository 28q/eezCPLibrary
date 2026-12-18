#include "../daily/linear-algebra/PatersonStockmeyer.hpp"
#include <array>
#include <cassert>
#include <random>

using namespace eez::daily;
using M=std::array<std::array<int,3>,3>;
static constexpr int mod=97;

static M multiply(const M& a,const M& b) {
    M c{};
    for (unsigned i=0;i<3;++i)
        for (unsigned j=0;j<3;++j)
            for (unsigned k=0;k<3;++k) c[i][j]=(c[i][j]+a[i][k]*b[k][j])%mod;
    return c;
}

int main() {
    std::mt19937 rng(669257);
    const auto draw=[&] {
        M out{};
        for (auto& row:out) for (auto& v:row) v=rng()%mod;
        return out;
    };
    M identity{};
    for (unsigned i=0;i<3;++i) identity[i][i]=1;
    const auto add_scaled=[](M& z,int a,const M& x){
        for (unsigned i=0;i<3;++i)
            for (unsigned j=0;j<3;++j) z[i][j]=(z[i][j]+a*x[i][j])%mod;
    };
    const auto matrix_scale_add=[](M& z,const M& a,const M& x) {
        const auto term=multiply(a,x);
        for (unsigned i=0;i<3;++i)
            for (unsigned j=0;j<3;++j) z[i][j]=(z[i][j]+term[i][j])%mod;
    };
    for (int z=0;z<1100;++z) {
        const auto base=draw();
        const std::size_t terms=1+rng()%100;
        const std::size_t manual=z%2?rng()%(terms+1):0;
        std::size_t calls=0;
        const auto measured=[&](const M& x,const M& y) { ++calls;return multiply(x,y); };
        PatersonStockmeyer plan(base,identity,terms,measured,manual);
        const auto block=plan.block_size();
        const auto baked=block>1?(block-2)+(terms>block?1U:0U):0U;
        assert(calls==baked&&plan.capacity()==terms);
        if (!manual) assert(block*block>=terms&&(block-1)*(block-1)<terms);
        for (int query=0;query<4;++query) {
            const std::size_t size=rng()%(terms+1);
            std::vector<int> scalar(size);
            std::vector<M> matrix(size);
            for (auto& c:scalar) c=rng()%mod;
            for (auto& c:matrix) c=draw();
            M expected_scalar{},expected_matrix{};
            for (std::size_t i=size;i-->0;) {
                expected_scalar=multiply(expected_scalar,base);
                add_scaled(expected_scalar,scalar[i],identity);
                expected_matrix=multiply(expected_matrix,base);
                matrix_scale_add(expected_matrix,matrix[i],identity);
            }
            const auto before=calls;
            assert(plan.evaluate<int>(scalar,M{},add_scaled)==expected_scalar);
            assert(plan.evaluate<M>(matrix,M{},matrix_scale_add)==expected_matrix);
            assert(calls-before==(size?2*((size-1)/block):0));
        }
    }
    auto q=PatersonStockmeyer(3LL,1LL,3,[](auto a,auto b){return a*b;});
    auto combine=[](auto& acc,auto c,auto x){acc+=c*x;};
    const std::vector<int> p{1,2,3};
    assert(q.evaluate<int>(p,0,combine)==34);
    try { (void)q.evaluate<int>(std::vector<int>(4),0,combine);assert(false); }
    catch (const std::length_error&) {}
    try { (void)PatersonStockmeyer(3LL,1LL,2,[](auto a,auto b){return a*b;},3);assert(false); }
    catch (const std::invalid_argument&) {}
}
