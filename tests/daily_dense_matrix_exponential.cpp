#include "../daily/linear-algebra/DenseMatrixExponential.hpp"
#include <cassert>
#include <limits>
#include <random>

using namespace eez::daily;
using R=long double;
using V=std::vector<R>;
using Mat=std::vector<V>;

static bool close(R a,R b,R tol=5e-12L) {
    return std::abs(a-b)<=tol*std::max({1.L,std::abs(a),std::abs(b)});
}
static void compare(const Mat& got,const Mat& ref,R tol=5e-12L) {
    assert(got.size()==ref.size());
    for (std::size_t i=0;i<got.size();++i)
        for (std::size_t j=0;j<got.size();++j) assert(close(got[i][j],ref[i][j],tol));
}

int main() {
    std::mt19937 rng(891461);
    for (int z=0;z<3300;++z) {
        const R a=(int(rng()%281)-140)/7.L,b=(int(rng()%281)-140)/7.L;
        const R c=(int(rng()%281)-140)/7.L,d=(int(rng()%281)-140)/7.L;
        const R t=(a+d)/2,q=(a-d)/2,e=q*q+b*c;
        R f=1,g=1;
        if (e>0) { const R s=std::sqrt(e);f=std::cosh(s);g=std::sinh(s)/s; }
        if (e<0) { const R s=std::sqrt(-e);f=std::cos(s);g=std::sin(s)/s; }
        const R scale=std::exp(t);
        const auto got=dense_matrix_exponential(Mat{ {a,b},{c,d} });
        assert(got.status==MatrixExponentialStatus::success);
        compare(got.value,Mat{ {scale*(f+g*q),scale*g*b},{scale*g*c,scale*(f-g*q)} });
    }
    for (int z=0;z<400;++z) {
        const std::size_t n=1+rng()%10;
        Mat q(n,V(n)),a(n,V(n)),ref(n,V(n));
        V eigen(n);
        for (std::size_t i=0;i<n;++i) { q[i][i]=1;eigen[i]=(int(rng()%300)-150)/25.L; }
        for (unsigned k=0;k<4*n;++k) {
            const auto i=rng()%n,j=rng()%n;
            if (i==j) continue;
            const R theta=rng()/10000.L,c=std::cos(theta),s=std::sin(theta);
            for (std::size_t h=0;h<n;++h) {
                const R x=q[i][h],y=q[j][h];
                q[i][h]=c*x-s*y;
                q[j][h]=s*x+c*y;
            }
        }
        for (std::size_t i=0;i<n;++i) for (std::size_t j=0;j<n;++j)
            for (std::size_t k=0;k<n;++k) {
                a[i][j]+=q[k][i]*q[k][j]*eigen[k];
                ref[i][j]+=q[k][i]*q[k][j]*std::exp(eigen[k]);
            }
        const auto got=dense_matrix_exponential(a);
        assert(got.status==MatrixExponentialStatus::success);
        compare(got.value,ref);
    }
    Mat nil(30,V(30)),expect(30,V(30));
    for (std::size_t i=0;i<nil.size();++i) {
        if (i+1<nil.size()) nil[i][i+1]=2;
        R term=1;expect[i][i]=1;
        for (std::size_t j=i+1;j<nil.size();++j) { term*=2.L/(j-i);expect[i][j]=term; }
    }
    compare(dense_matrix_exponential(nil).value,expect);
    for (const R x:{0.001L,1.L,13.L,100000.L,1000000.L}) {
        const auto got=dense_matrix_exponential(Mat{ {0,-x},{x,0} });
        assert(got.status==MatrixExponentialStatus::success);
        compare(got.value,Mat{ {std::cos(x),-std::sin(x)},{std::sin(x),std::cos(x)} },5e-9L);
    }
    const auto capped=dense_matrix_exponential(Mat{ {100} },0);
    assert(capped.status==MatrixExponentialStatus::scaling_limit&&capped.required_squarings>0&&capped.value.empty());
    const R huge=2*std::log(std::numeric_limits<R>::max());
    assert(dense_matrix_exponential(Mat{ {huge} }).status==MatrixExponentialStatus::arithmetic_failure);
    assert(dense_matrix_exponential(Mat{ {-huge} }).value[0][0]==0);
    const auto zero=dense_matrix_exponential(Mat(4,V(4)));
    assert(zero.status==MatrixExponentialStatus::success&&zero.required_squarings==0&&zero.value[3][3]==1);
    assert(dense_matrix_exponential({}).status==MatrixExponentialStatus::success);
    try { (void)dense_matrix_exponential(Mat{ {1,2} });assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)dense_matrix_exponential(Mat{ {std::numeric_limits<R>::infinity()} });assert(false); }
    catch (const std::invalid_argument&) {}
}
