#include "../daily/linear-algebra/SymmetricJacobiEigen.hpp"
#include <cassert>
#include <limits>
#include <numbers>
#include <random>

using namespace eez::daily;
using R=long double;
using V=std::vector<R>;
using Mat=std::vector<V>;

static void verify_basis(const Mat& original,const SymmetricJacobiEigen& got,R tol) {
    const auto n=original.size();
    assert(got.eigenvectors.size()==n&&got.eigenvalues.size()==n);
    for (std::size_t i=0;i<n;++i) {
        if (i) assert(got.eigenvalues[i-1]<=got.eigenvalues[i]);
        for (std::size_t j=0;j<n;++j) {
            R dot=0,av=0;
            for (std::size_t k=0;k<n;++k) {
                dot+=got.eigenvectors[i][k]*got.eigenvectors[j][k];
                av+=original[j][k]*got.eigenvectors[i][k];
            }
            assert(std::abs(dot-(i==j?1:0))<tol);
            assert(std::abs(av-got.eigenvalues[i]*got.eigenvectors[i][j])<tol);
        }
    }
}

int main() {
    std::mt19937 rng(816453);
    for (int z=0;z<1000;++z) {
        const std::size_t n=1+rng()%18;
        Mat q(n,V(n)),a(n,V(n));
        V lambda(n);
        for (std::size_t i=0;i<n;++i) {
            q[i][i]=1;
            lambda[i]=(int(rng()%81)-40)/8.L;
        }
        for (unsigned t=0;t<5*n;++t) {
            const auto i=rng()%n,j=rng()%n;
            if (i==j) continue;
            const R theta=(int(rng()%300)-150)/77.L;
            const R c=std::cos(theta),s=std::sin(theta);
            for (std::size_t k=0;k<n;++k) {
                const R x=q[i][k],y=q[j][k];
                q[i][k]=c*x-s*y;
                q[j][k]=s*x+c*y;
            }
        }
        for (std::size_t i=0;i<n;++i) for (std::size_t j=i;j<n;++j) {
            R x=0;
            for (std::size_t k=0;k<n;++k) x+=lambda[k]*q[k][i]*q[k][j];
            a[i][j]=a[j][i]=x;
        }
        auto out=symmetric_jacobi_eigen(a);
        assert(out.status==SymmetricEigenStatus::converged&&out.max_scaled_off_diagonal<=1e-14L);
        std::sort(lambda.begin(),lambda.end());
        for (std::size_t i=0;i<n;++i) assert(std::abs(out.eigenvalues[i]-lambda[i])<1e-10L);
        verify_basis(a,out,1e-10L);
    }
    constexpr unsigned n=73;
    Mat toeplitz(n,V(n));
    for (unsigned i=1;i<n;++i) toeplitz[i-1][i]=toeplitz[i][i-1]=1;
    const auto tri=symmetric_jacobi_eigen(toeplitz);
    assert(tri.status==SymmetricEigenStatus::converged);
    for (unsigned i=0;i<n;++i) {
        const auto want=-2*std::cos(std::numbers::pi_v<R>*(i+1)/(n+1));
        assert(std::abs(tri.eigenvalues[i]-want)<1e-10L);
    }
    verify_basis(toeplitz,tri,1e-10L);
    const auto range=std::numeric_limits<R>::max();
    const auto wide=symmetric_jacobi_eigen(Mat{ {0,range/2},{range/2,0} });
    assert(wide.status==SymmetricEigenStatus::converged&&wide.eigenvalues[0]==-range/2&&wide.eigenvalues[1]==range/2);
    const auto overflow=symmetric_jacobi_eigen(Mat{ {range,range},{range,range} });
    assert(overflow.status==SymmetricEigenStatus::overflow&&overflow.eigenvectors.empty());
    const auto zero=symmetric_jacobi_eigen(Mat(6,V(6)));
    assert(zero.status==SymmetricEigenStatus::converged&&zero.sweeps==0&&zero.eigenvalues==V(6));
    assert(symmetric_jacobi_eigen({}).status==SymmetricEigenStatus::converged);
    const auto limited=symmetric_jacobi_eigen(Mat{ {1,2},{2,3} },1e-16L,0);
    assert(limited.status==SymmetricEigenStatus::sweep_limit&&limited.sweeps==0);
    try { (void)symmetric_jacobi_eigen(Mat{ {1,2},{1,0} });assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)symmetric_jacobi_eigen(Mat{ {1,2} });assert(false); }
    catch (const std::invalid_argument&) {}
}
