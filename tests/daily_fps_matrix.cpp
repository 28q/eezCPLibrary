#include "../daily/fps/MatrixSeries.hpp"
#include <cassert>
#include <random>

using namespace eez::daily::fps998;
using M=SeriesMatrix;

static M naive(const M& a,const M& b,usize n) {
    M c(a.size(),std::vector<Series>(b[0].size(),Series(n)));
    for (usize i=0; i<a.size(); ++i)
        for (usize j=0; j<b[0].size(); ++j)
            for (usize k=0; k<b.size(); ++k)
                for (usize t=0; t<n; ++t)
                    for (usize s=0; s<=t; ++s)
                        c[i][j][t]+=a[i][k].coeff(s)*b[k][j].coeff(t-s);
    return c;
}
int main() {
    std::mt19937 rng(20261220);
    for (usize n:{0,1,2,3,9,32,66,129}) for (usize d=1; d<=4; ++d) {
        M a(d,std::vector<Series>(d,Series(n+2))),unit(d,std::vector<Series>(d,Series(n)));
        M b(d,std::vector<Series>(2,Series(n)));
        for (usize i=0; i<d; ++i) {
            if (n) unit[i][i][0]=1;
            for (usize j=0; j<d; ++j) {
                for (auto& x:a[i][j]) x=rng();
                a[i][j][0]=i+j==d-1 ? i+1 : 0;
            }
            for (auto& f:b[i]) for (auto& x:f) x=rng();
        }
        auto inv=matrix_inv(a,n);
        assert(naive(a,inv,n)==unit);
        assert(naive(inv,a,n)==unit);
        assert(naive(a,matrix_solve(a,b,n),n)==b);
        assert(matrix_pow(a,0,n)==unit);
        assert(matrix_pow(a,3,n)==naive(a,naive(a,a,n),n));
    }
    try { matrix_inv({{{1},{2}},{{2},{4}}},2); assert(false); }
    catch (const std::domain_error&) {}
    try { matrix_mul({{{1}}},{{{1}},{{2}}},1); assert(false); }
    catch (const std::invalid_argument&) {}
}
