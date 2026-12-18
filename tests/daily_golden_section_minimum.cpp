#include "../daily/optimization/GoldenSectionMinimum.hpp"
#include <cassert>
#include <limits>
#include <random>

using namespace eez::daily;
using R=long double;

int main() {
    std::mt19937 rng(523929);
    for (unsigned z=0;z<4300;++z) {
        const R target=(int(rng()%100001)-50000)/1000.L;
        const R a=target-(1+rng()%1000)/100.L,b=target+(1+rng()%1000)/100.L;
        const R l=0.01L+(rng()%156)/10.L,r=0.01L+(rng()%156)/10.L;
        const R gap=z%5==0?std::min(target-a,b-target)/4:0;
        std::size_t calls=0;
        const auto f=[&](R x){
            ++calls;
            assert(a<=x&&x<=b);
            if (x<target-gap) { const R dx=target-gap-x;return (z%3?dx*dx:dx)*l; }
            if (x>target+gap) { const R dx=x-target-gap;return (z%3?dx*dx:dx)*r; }
            return 0.L;
        };
        const auto ans=golden_section_minimum(f,a,b,1e-13L,1e-16L);
        assert(ans.status==GoldenMinimumStatus::tolerance);
        assert(ans.left<=target+gap&&ans.right>=target-gap&&ans.left<=ans.best&&ans.best<=ans.right);
        assert(ans.right-ans.left<2e-13L);
        assert(ans.evaluations==calls&&calls<120&&f(ans.best)==ans.f_best);
    }
    const auto inc=golden_section_minimum([](R x){return x;},-6,7);
    assert(inc.left==-6&&inc.best==-6&&inc.f_best==-6);
    const auto dec=golden_section_minimum([](R x){return -x;},-6,7);
    assert(dec.right==7&&dec.best==7&&dec.f_best==-7);
    const auto near=std::nextafter(1.L,2.L);
    const auto precision=golden_section_minimum([](R x){return x;},1,near,0,0);
    assert(precision.status==GoldenMinimumStatus::resolution&&precision.evaluations==2&&precision.best==1);
    const auto stop=golden_section_minimum([](R x){return x*x;},-2,3,0,0,5);
    assert(stop.status==GoldenMinimumStatus::budget&&stop.left<=0&&0<=stop.right&&stop.evaluations==8);
    const auto point=golden_section_minimum([](R x){return x*x;},8,8);
    assert(point.status==GoldenMinimumStatus::tolerance&&point.evaluations==1&&point.f_best==64);
    const R max=std::numeric_limits<R>::max();
    const auto wide=golden_section_minimum([&](R x){const auto y=x/max;return y*y;},-max,max,max*1e-12L,0);
    assert(wide.status==GoldenMinimumStatus::tolerance&&wide.left<=0&&wide.right>=0);
    const auto flat=golden_section_minimum([](R){return 0;},-9,12);
    assert(flat.status==GoldenMinimumStatus::tolerance&&flat.left<=flat.best&&flat.best<=flat.right);
    try { (void)golden_section_minimum([](R){return 0;},4,3);assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)golden_section_minimum([](R){return std::numeric_limits<R>::infinity();},0,1);assert(false); }
    catch (const std::domain_error&) {}
}
