#include "../daily/linear-algebra/ScaledPivotLU.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using R=long double;
using V=std::vector<R>;
using M=std::vector<V>;

static R independent_det(const M& a) {
    if (a.empty()) return 1;
    R det=0;
    for (std::size_t j=0;j<a.size();++j) {
        M minor(a.begin()+1,a.end());
        for (auto& row:minor) row.erase(row.begin()+j);
        det+=(j%2?-1:1)*a[0][j]*independent_det(minor);
    }
    return det;
}

int main() {
    std::mt19937 rng(52591);
    for (int trial=0;trial<1700;++trial) {
        const std::size_t n=1+rng()%18;
        M a(n,V(n));
        for (std::size_t i=0;i<n;++i) {
            R row=0;
            for (std::size_t j=0;j<n;++j) if (i!=j) {
                a[i][j]=(int(rng()%11)-5)/4.L;
                row+=std::abs(a[i][j]);
            }
            a[i][i]=row+2;
        }
        std::shuffle(a.begin(),a.end(),rng);
        for (auto& row:a) {
            const auto slope=std::ldexp((rng()%2)?1.L:-1.L,int(rng()%31)-15);
            for (auto& x:row) x*=slope;
        }
        const ScaledPivotLU lu(a);
        assert(lu.usable()&&lu.size()==n);
        if (n<=6) {
            const auto d=independent_det(a);
            const auto got=lu.determinant_log();
            assert(got&&got->sign==(d<0?-1:1)&&std::abs(got->log_abs-std::log(std::abs(d)))<1e-11L);
        }
        for (int j=0;j<3;++j) {
            V target(n),b(n),c(n);
            for (auto& x:target) x=R(int(rng()%200)-100)/16;
            for (std::size_t i=0;i<n;++i)
                for (std::size_t k=0;k<n;++k) {
                    b[i]+=a[i][k]*target[k];
                    c[i]+=a[k][i]*target[k];
                }
            const auto x=lu.solve(b),y=lu.solve_transposed(c);
            assert(x&&y);
            for (std::size_t i=0;i<n;++i) {
                assert(std::abs((*x)[i]-target[i])<1e-9L);
                assert(std::abs((*y)[i]-target[i])<1e-9L);
            }
        }
    }
    const R max=std::numeric_limits<R>::max(),min=std::numeric_limits<R>::min();
    const ScaledPivotLU wide(M{ {-max/2,0},{0,min} });
    assert(wide.usable()&&wide.determinant_log()->sign==-1);
    assert(wide.solve(V{-max/4,2*min})==V({0.5L,2.L}));
    assert(wide.solve_transposed(V{max/4,min})==V({-0.5L,1.L}));
    const ScaledPivotLU huge(M{ {max,0},{0,max} });
    assert(huge.determinant_log()->log_abs>std::log(max));
    const ScaledPivotLU singular(M{ {1,2},{2,4} });
    assert(singular.status()==ScaledLUStatus::small_pivot&&!singular.determinant_log()&&!singular.solve(V{3,6}));
    const auto e=std::numeric_limits<R>::epsilon();
    const M tiny_pivot{ {1,1},{1,1+16*e} };
    assert(!ScaledPivotLU(tiny_pivot).usable()&&ScaledPivotLU(tiny_pivot,0).usable());
    assert(ScaledPivotLU(M{}).solve(V{})==V{}&&ScaledPivotLU(M{}).determinant_log()->sign==1);
    try { (void)wide.solve(V{1});assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)wide.solve(V{0,max});assert(false); }
    catch (const std::overflow_error&) {}
    try { (void)ScaledPivotLU(M{ {0.0L},{0.0L,1.0L} });assert(false); }
    catch (const std::invalid_argument&) {}
}
