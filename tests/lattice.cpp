#include <chrono>
#include <iostream>
#include "../geometry/lattice.hpp"
#include <cassert>
#include <random>
#include <vector>

using namespace lattice;

template<class Test>
Sums brute(Box b, const Test& yes) {
    Sums s;
    for (ll x=b.xl; x<=b.xr; ++x)
        for (ll y=b.yl; y<=b.yr; ++y)
            if (yes(x,y)) s += {1,x,y};
    return s;
}

void verify(const Region& f, Box b, const Sums& want, Engine engine=Engine::automatic) {
    auto got = sum_points(f,b,engine);
    assert(got.count==want.count && got.sum_x==want.sum_x && got.sum_y==want.sum_y);
    assert(count_points(f,b,engine)==want.count);
}

int main() {
    const auto x=X(), y=Y();
    Box b{-13,13,-14,14};
    const auto disk=sq(x)+sq(y)<=81;
    const auto ellipse=4*sq(x-1)+9*sq(y+2)<=144;
    const auto parabola=y<=sq(x-2)-4;
    const auto hyperbola=sq(y)-sq(x)>=4;
    const auto f=(disk && !ellipse) || (parabola ^ hyperbola);
    auto expected=brute(b,[](ll i,ll j) {
        const bool d=i*i+j*j<=81, e=4*(i-1)*(i-1)+9*(j+2)*(j+2)<=144;
        const bool p=j<=(i-2)*(i-2)-4, h=j*j-i*i>=4;
        return (d && !e) || (p!=h);
    });
    for (auto engine:{Engine::automatic,Engine::curves,Engine::columns}) verify(f,b,expected,engine);

    const auto quotient=(x+2)/(x-1);
    const auto rational=(y<=quotient) && (y>=rat(-3,2));
    verify(rational,b,brute(b,[](ll i,ll j) {
        return i!=1 && (i>1 ? j*(i-1)<=i+2 : j*(i-1)>=i+2) && 2*j>=-3;
    }));
    const auto hole=1/(1/(x-1))==x-1;
    assert(!contains(hole,1,0) && contains(hole,0,0));
    assert(!contains(rational,1,0) && contains(!rational,1,0));

    const auto high=y*y*y+x*y<=0;
    verify(high,b,brute(b,[](ll i,ll j){return j*j*j+i*j<=0;}),Engine::columns);
    // Neither axis supports the curve sweep for this predicate.
    const auto fallback=sq(x)*sq(y)<=16;
    verify(fallback,b,brute(b,[](ll i,ll j){return i*i*j*j<=16;}));
    try { (void)count_points(fallback,b,Engine::curves); assert(false); }
    catch (const std::invalid_argument&) {}

    const auto linear=(y<=2*x+2 || !(y<=-x+1)) && (y>=x-4 || x<=3);
    const auto want=brute(b,[](ll i,ll j){return (j<=2*i+2 || j>-i+1) && (j>=i-4 || i<=3);});
    assert(fast::count_2cnf(linear,b)==want.count);
    verify(linear,b,want);
    assert(fast::count_halfplanes(x>=0 && y>=0 && x+y<=3,b)==10);
    assert(fast::count_halfplanes(x>=0 && y>=0 && x+y<=1000000000,
                                  {0,1000000000,0,1000000000})==Z(500000001500000001LL));

    auto ceil_shape=[](ll i){return Z(i-2)*(i-2)-11;};
    auto fk=[&](ll i,Z k){return floor_div(k*ceil_shape(i),3);};
    auto df=[&](ll i,ll j,Z d){return sign(ceil_shape(j)-ceil_shape(i)-d*3);};
    auto below_parabola=below(Shape::convex,fk,df);
    verify(below_parabola,b,brute(b,[](ll i,ll j){return 3*j<=(i-2)*(i-2)-11;}));
    verify(!below_parabola,b,brute(b,[](ll i,ll j){return 3*j>(i-2)*(i-2)-11;}));
    verify(below_parabola && x<0,b,brute(b,[](ll i,ll j){return i<0 && 3*j<=(i-2)*(i-2)-11;}));
    assert(convex_floor_sum(-20,21,Shape::convex,fk,df)==fast::quadratic_floor_sum(-20,21,1,-4,-7,3));
    assert(count_points(f,{2,1,0,0})==0);

    try { (void)count_points(Region(true), {0,LLONG_MAX,0,0}); assert(false); }
    catch (const std::invalid_argument&) {}
    const Z scale=1000000000000000000LL;
#ifdef EEZ_LATTICE_BIGINT
    const Z huge=scale*scale*scale;
    assert(fast::floor_sum(0,5,0,huge,1)==huge*5);
#else
    try { (void)(scale*scale*scale); assert(false); }
    catch (const std::overflow_error&) {}
#endif

    // Wide, curved input: compare the sweep to an exact independent column count.
    constexpr ll radius=1000;
    Z circle_count=0;
    for (ll i=-radius; i<=radius; ++i) {
        ll lo=0,hi=radius+1;
        while (hi-lo>1) {
            ll mid=(lo+hi)/2;
            if (i*i+mid*mid<=radius*radius) lo=mid;
            else hi=mid;
        }
        circle_count+=2*lo+1;
    }
    assert(count_points(sq(x)+sq(y)<=radius*radius,{-radius,radius,-radius,radius})==circle_count);

    std::mt19937 rng(93);
    auto coeff=[&]()->ll{return int(rng()%9)-4;};
    for (int t=0; t<320; ++t) {
        ll a=coeff(),c=coeff(),d=coeff(),e=coeff(),g=coeff(),h=coeff();
        ll j=coeff(),k=coeff(),m=coeff(),n=coeff(),p=coeff(),q=coeff();
        auto r1=a*sq(x)+c*x*y+d*sq(y)+e*x+g*y<=h;
        auto r2=j*sq(x)+k*x*y+m*sq(y)+n*x+p*y<=q;
        auto r=(r1 || r2) && !(r1 && r2);
        auto s=brute(b,[&](ll i,ll z){
            return (a*i*i+c*i*z+d*z*z+e*i+g*z<=h)!=(j*i*i+k*i*z+m*z*z+n*i+p*z<=q);
        });
        verify(r,b,s,Engine::curves);
        verify(r,b,s,Engine::columns);
        for (ll mod:{-5LL,3LL}) {
            Z line=0, quad=0;
            for (ll i=-30; i<25; ++i) {
                line+=floor_div(a*i+c,mod);
                quad+=floor_div(a*i*i+c*i+d,mod);
            }
            assert(fast::floor_sum(-30,25,a,c,mod)==line);
            assert(fast::quadratic_floor_sum(-30,25,a,c,d,mod)==quad);
        }
    }

#ifndef EEZ_LATTICE_BIGINT
    // Deterministic smoke benchmark. Check the result, never gate on runner speed.
    auto measure=[](const char* name,auto work) {
        auto start=std::chrono::steady_clock::now();
        Z z=work();
        auto us=std::chrono::duration_cast<std::chrono::microseconds>(
            std::chrono::steady_clock::now()-start).count();
        std::cout<<name<<" "<<us<<" us, checksum "<<str(z)<<std::endl;
    };
    measure("affine",[] {
        std::mt19937 r(724);
        Z z=0;
        for(int i=0;i<200000;++i) {
            ll a=r()%1000000000+1;
            z+=fast::floor_sum(1,1000000001,a,-241,1000000007);
        }
        return z;
    });
    measure("region",[&] {
        Z z=0;
        for(ll i=1;i<=30000;++i)
            z+=count_points(23*y<=i*x+41,{-3000,3000,-10000,10000});
        return z;
    });
    measure("circle",[&] {
        return count_points(sq(x)+sq(y)<=1000000000000LL,{-1000000,1000000,-1000000,1000000});
    });
#endif
}
