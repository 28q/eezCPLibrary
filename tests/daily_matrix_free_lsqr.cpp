#include "../daily/linear-algebra/MatrixFreeLSQR.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using R=long double;
using V=std::vector<R>;
using Mat=std::vector<V>;

int main() {
    std::mt19937 rng(909112);
    for (int trial=0;trial<1500;++trial) {
        const auto n=1+rng()%16;
        Mat a(n,V(n));
        for (std::size_t i=0;i<n;++i) {
            R row=0;
            for (std::size_t j=0;j<n;++j) if (i!=j) {
                a[i][j]=(int(rng()%15)-7)/11.L;
                row+=std::abs(a[i][j]);
            }
            a[i][i]=row+2;
        }
        std::size_t applications=0,transposes=0;
        const auto apply=[&](std::span<const R> x) {
            ++applications;
            V out(2*n);
            for (std::size_t i=0;i<n;++i) {
                for (std::size_t j=0;j<n;++j) out[i]+=a[i][j]*x[j];
                out[n+i]=out[i];
            }
            return out;
        };
        const auto transpose=[&](std::span<const R> x) {
            ++transposes;
            V out(n);
            for (std::size_t j=0;j<n;++j)
                for (std::size_t i=0;i<n;++i) out[j]+=a[i][j]*(x[i]+x[n+i]);
            return out;
        };
        V truth(n),initial(n);
        for (auto& t:truth) t=(int(rng()%201)-100)/13.L;
        for (auto& t:initial) t=(int(rng()%201)-100)/13.L;
        auto rhs=apply(truth);
        R ref=0;
        if (trial%2)
            for (std::size_t i=0;i<n;++i) {
                const R noise=(int(rng()%200)-100)/20.L;
                ref+=2*noise*noise;
                rhs[i]+=noise;rhs[n+i]-=noise; // Exactly in the orthogonal complement to [A;A].
            }
        applications=0;
        const auto out=matrix_free_lsqr(apply,transpose,rhs,n,{160,7,1e-12L,0,0},initial);
        assert(out.status==LSQRStatus::residual_tolerance||out.status==LSQRStatus::stationary);
        assert(out.applications==applications&&out.transpose_applications==transposes);
        for (std::size_t i=0;i<n;++i) assert(std::abs(out.x[i]-truth[i])<1e-8L);
        assert(std::abs(out.residual_norm-std::sqrt(ref))<1e-8L);
        const auto ax=apply(out.x);
        V r(rhs.size());
        for (std::size_t i=0;i<rhs.size();++i) r[i]=rhs[i]-ax[i];
        R norm=0;
        for (const auto y:transpose(r)) norm=std::hypot(norm,y);
        assert(norm==out.normal_residual_norm);
    }
    const auto a=[](std::span<const R> x){return V{2*x[0],0,3*x[0]};};
    const auto at=[](std::span<const R> y){return V{2*y[0]+3*y[2],0};};
    const V b{4,9,6},initial{1,17};
    const auto deficient=matrix_free_lsqr(a,at,b,2,{},initial);
    assert(deficient.status==LSQRStatus::stationary&&std::abs(deficient.x[0]-2)<1e-12L&&deficient.x[1]==17);
    assert(std::abs(deficient.residual_norm-9)<1e-12L);
    const auto exhausted=matrix_free_lsqr(a,at,b,2,{0,8,1e-10L,0,0});
    assert(exhausted.status==LSQRStatus::iteration_limit&&exhausted.iterations==0);
    const auto infcase=matrix_free_lsqr([](std::span<const R>){return V(3,std::numeric_limits<R>::infinity());},at,b,2);
    assert(infcase.status==LSQRStatus::breakdown);
    try { (void)matrix_free_lsqr(a,at,b,2,{1,0,1e-10L,0,0});assert(false); }
    catch (const std::invalid_argument&) {}
    const auto forward=[](std::span<const R> x) {
        V y(x.size()+3);
        for (std::size_t i=0;i<x.size();++i) y[i]=(1+i%7)*x[i];
        return y;
    };
    const auto backward=[](std::span<const R> y) {
        V x(y.size()-3);
        for (std::size_t i=0;i<x.size();++i) x[i]=(1+i%7)*y[i];
        return x;
    };
    const V target(2000,3);
    auto rhs=forward(target);
    rhs.back()=2;
    const auto big=matrix_free_lsqr(forward,backward,rhs,target.size());
    assert(big.status==LSQRStatus::stationary&&std::abs(big.residual_norm-2)<1e-10L);
    for (const auto q:big.x) assert(std::abs(q-3)<1e-9L);
}
