#include "../daily/optimization/NelderMead.hpp"
#include <array>
#include <cassert>
#include <random>

int main() {
    using eez::daily::nelder_mead;
    using V=std::vector<double>;
    using S=std::span<const double>;
    // Analytic minimizers of random nonseparable positive-definite quadratics.
    std::mt19937 rng(210545);
    auto rnd=[&](int hi){return static_cast<int>(rng()%static_cast<unsigned>(hi));};
    for (int z=0;z<550;++z) {
        const std::size_t n=static_cast<std::size_t>(1+rnd(6));
        V target(n),initial(n),cross(n);
        for (std::size_t i=0;i<n;++i) {
            target[i]=rnd(201)-100;
            initial[i]=target[i]+rnd(61)-30;
            cross[i]=(rnd(201)-100)*0.01;
        }
        double scale=(1+rnd(7))*0.5;
        auto f=[&](S x) {
            double sum=0,v=0;
            for (std::size_t i=0;i<n;++i) {
                const double d=x[i]-target[i];
                sum+=d*d*(static_cast<double>(i)+1);
                v+=d*cross[i];
            }
            return scale*sum+v*v;
        };
        std::vector<V> simplex(n+1,initial);
        for (std::size_t i=0;i<n;++i) simplex[i+1][i]+=1+rnd(9);
        auto r=nelder_mead(simplex,f,1e-8,1e-11,2200);
        assert(r.converged&&r.value<1e-13&&f(r.point)==r.value);
        for (std::size_t i=0;i<n;++i) assert(std::abs(r.point[i]-target[i])<1e-6);
    }
    auto rb=[](S x){return std::pow(1-x[0],2)+100*std::pow(x[1]-x[0]*x[0],2);};
    auto r=nelder_mead<double>({{-1.2,1},{-1,1},{-1.2,1.2}},rb,1e-9,1e-12,3000);
    assert(r.converged&&r.value<1e-14&&std::abs(r.point[0]-1)<1e-6);
    // Exact one-step independent fixture for each decision in one dimension.
    // Table values for x = -2,-1,-1/2,0,1/2,1.
    for (std::array<double,8> row: {
            std::array<double,8>{-2,-1,0,1,2,3,-2,4}, // expansion
            {-0.5,-1,0,1,2,3,-1,4},                 // expansion rejected
            {9,2,1,0,4,3,0,4},                      // outside contraction
            {9,4,8,0,1,3,0,4},                      // inside contraction
            {9,4,8,0,3,3,0,5}}) {                   // unsuccessful contraction -> shrink
        auto f=[&](S x) {
            const double k=x[0];
            if(k==-2) return row[0];
            if(k==-1) return row[1];
            if(k==-0.5) return row[2];
            if(k==0) return row[3];
            if(k==0.5) return row[4];
            assert(k==1);
            return row[5];
        };
        auto p=nelder_mead<double>({{0},{1}},f,0.,0.,1);
        assert(p.iterations==1&&p.evaluations==row[7]&&p.point[0]==row[6]);
    }
    // Dimension two ordinary reflection branch; record each objective argument.
    std::vector<V> calls;
    auto trace=[&](S x) {
        calls.emplace_back(x.begin(),x.end());
        return x[1]<0 ? 0.5 : x[0]/2+2*x[1];
    };
    auto q=nelder_mead<double>({{0,0},{2,0},{0,2}},trace,0.,0.,1);
    assert(q.evaluations==4 && calls[3]==V({2,-2}));
    auto barrier=[](S x) { return x[0]<0 ? std::numeric_limits<double>::quiet_NaN() :
        (x[0]-0.25)*(x[0]-0.25); };
    r=nelder_mead<double>({{0},{1}},barrier,1e-10,1e-13,200);
    assert(r.converged&&r.point[0]==0.25);
    r=nelder_mead<double>({{0},{1}},barrier,0.,0.,0);
    assert(!r.converged&&r.evaluations==2&&r.iterations==0);
    auto flat=[](S){return 10.;};
    r=nelder_mead<double>({{-1e300},{1e300}},flat,1e295,0.,100);
    assert(r.converged&&r.iterations>10);
    for (auto invalid:std::vector<std::vector<V>>{{},{{0},{1,2}},{{-1},{1}},{{INFINITY},{1}}}) {
        try { (void)nelder_mead(invalid,barrier,1e-8,1e-8,10); assert(false); }
        catch (const std::invalid_argument&) {}
    }
}
