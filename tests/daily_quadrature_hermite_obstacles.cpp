#include "../daily/dp/SparseObstaclePaths.hpp"
#include "../daily/linear-algebra/RowHermiteNormalForm.hpp"
#include "../daily/math/GaussLegendreQuadrature.hpp"
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>

using namespace eez::daily;
using L=long long;
using Mat=std::vector<std::vector<L>>;
using U=std::uint64_t;
using Point=std::pair<U,U>;

static Mat product(const Mat& u,const Mat& a) {
    Mat p(u.size(),std::vector<L>(a.empty()?0:a.front().size()));
    for (std::size_t i=0;i<p.size();++i)
        for (std::size_t j=0;j<p[i].size();++j)
            for (std::size_t k=0;k<a.size();++k) p[i][j]+=u[i][k]*a[k][j];
    return p;
}

static L det(const Mat& a) {
    if (a.empty()) return 1;
    L d=0;
    for (std::size_t c=0;c<a.size();++c) {
        Mat b(a.begin()+1,a.end());
        for (auto& r:b) r.erase(r.begin()+c);
        d+=(c%2?-1:1)*a[0][c]*det(b);
    }
    return d;
}

int main() {
    std::mt19937 rng(20261219);
    const auto choose=[](U n,U k) {
        k=std::min(k,n-k);
        L x=1;
        for (U i=1;i<=k;++i) x=x*L(n+1-i)/L(i);
        return x;
    };
    for (int z=0;z<3500;++z) {
        U h=rng()%9,w=rng()%9;
        Mat direct(h+1,std::vector<L>(w+1));
        std::vector<std::vector<bool>> mask(h+1,std::vector<bool>(w+1));
        std::vector<Point> blocked;
        const auto k=rng()%20;
        for (unsigned j=0;j<k;++j) {
            U x=rng()%(h+3),y=rng()%(w+3);
            blocked.emplace_back(x,y);
            if (x<=h&&y<=w) mask[x][y]=true;
        }
        for (U i=0;i<=h;++i) for (U j=0;j<=w;++j) if (!mask[i][j])
            direct[i][j]=i||j?(i?direct[i-1][j]:0)+(j?direct[i][j-1]:0):1;
        assert(sparse_obstacle_paths<L>({h,w},blocked,choose)==direct[h][w]);
    }
    const U max=std::numeric_limits<U>::max();
    assert(sparse_obstacle_paths<L>({max,0},{},[](U n,U k){assert(n==k);return 1;})==1);
    try { (void)sparse_obstacle_paths<L>({max,1},{},choose); assert(false); }
    catch (const std::overflow_error&) {}

    for (std::size_t q=1;q<=512;++q) {
        if (q>80 && q!=127 && q!=256 && q!=511 && q!=512) continue;
        const GaussLegendreQuadrature g(q);
        const auto& nodes=g.points();
        assert(nodes.size()==q);
        for (std::size_t i=0;i<q;++i) {
            assert(nodes[i].first>-1&&nodes[i].first<1&&nodes[i].second>0);
            if (i) assert(nodes[i-1].first<nodes[i].first);
        }
        for (std::size_t d=0;d<2*q;d+=q<=80?1:7) {
            const auto v=g.integrate(-1,1,[&](long double x){return std::pow(x,static_cast<int>(d));});
            assert(std::abs(v-(d%2?0.L:2.L/(d+1)))<2e-13L);
        }
        const auto sin=[](long double x){return std::sin(x);};
        if (q>=12)
            assert(std::abs(g.integrate(3,1,sin)-(std::cos(3.L)-std::cos(1.L)))<2e-13L);
        assert(g.integrate(1,1,[](long double){assert(false);return 0;})==0);
    }
    try { (void)GaussLegendreQuadrature(0); assert(false); }
    catch (const std::invalid_argument&) {}

    for (int z=0;z<3000;++z) {
        const auto n=rng()%6,m=rng()%8;
        std::size_t row=0;
        Mat h(n,std::vector<L>(m));
        std::vector<std::size_t> pivots;
        for (std::size_t j=0;j<m && row<n;++j) {
            if (rng()%3==0) continue;
            h[row][j]=1+rng()%6;
            for (std::size_t i=0;i<row;++i) h[i][j]=rng()%h[row][j];
            for (std::size_t l=j+1;l<m;++l) h[row][l]=L(rng()%13)-6;
            ++row;
            pivots.push_back(j);
        }
        Mat a=h;
        for (int q=0;q<8&&n;++q) {
            const auto i=rng()%n,j=rng()%n;
            if (i==j) for (auto& v:a[i]) v=-v;
            else if (rng()%2) a[i].swap(a[j]);
            else {
                const L sign=rng()%2?1:-1;
                for (std::size_t k=0;k<m;++k) a[i][k]+=a[j][k]*sign;
            }
        }
        const auto out=row_hermite_normal_form(a,m,true);
        assert(out.form==h&&out.pivot_columns==pivots&&out.left);
        const auto d=det(*out.left);
        assert((d==-1||d==1)&&product(*out.left,a)==h);
        const auto compact=row_hermite_normal_form(a,m);
        assert(compact.form==h && !compact.left);
    }
    try { (void)row_hermite_normal_form(Mat{{1,2}},1); assert(false); }
    catch (const std::invalid_argument&) {}
}
