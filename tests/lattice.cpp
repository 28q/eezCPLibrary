#include <chrono>
#include <iostream>
#include "../fast/geometry/lattice.hpp"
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

    // An irrational coefficient may multiply any affine expression. Include
    // negative axes, zero ties, strict comparisons and two fields in one region.
    auto root=sqrt_expr(2);
    auto sign2=[](ll u,ll v,ll d) {
        if(v<0) return u>=0 || u*u<=d*v*v;
        return u>=0 && u*u>=d*v*v;
    }; // u >= sqrt(d)*v
    auto irrational=((root+1)*x+(2-root)*y<=3*root+4) && (y>sqrt_expr(3)*x);
    auto predicate=[&](ll i,ll j) {
        return sign2(4-i-2*j,i-j-3,2) && !sign2(-j,-i,3);
    };
    auto exact=brute(b,predicate);
    for(auto e:{Engine::automatic,Engine::curves,Engine::columns}) verify(irrational,b,exact,e);
    for(ll i=-12;i<=12;++i) for(ll j=-14;j<=14;++j)
        assert(contains(irrational,i,j)==predicate(i,j));
    verify(y<=x/(root+1),b,brute(b,[&](ll i,ll j){return sign2(-i-j,-i,2);}));
    assert(count_points(sqrt_expr(8)*x==2*root*x,b)==27*29);
    assert(count_points(root*x==y,b)==1);
    assert(count_points(sqrt_expr(49)*x==y,b)==5);
    assert(count_points(root*x>=y,b)==count_halfplanes(root*x>=y,b));
    try { (void)sqrt_expr(-1); assert(false); } catch(const std::domain_error&) {}
    try { (void)(root+sqrt_expr(3)); assert(false); } catch(const std::invalid_argument&) {}
    assert(floor_sum(0,10,3,1,2)==fast::floor_sum(0,10,3,1,2));
    assert(quadratic_floor_sum(0,10,1,2,3,4)==fast::quadratic_floor_sum(0,10,1,2,3,4));
    for(ll d=0;d<=120;++d) {
        Z want=0,affine=0;
        for(ll i=-41;i<=58;++i) {
            auto sf=[&](ll k)->Z{
                Z t=Z(k)*k*d, r=isqrt(t);
                return k<0?-r-(r*r!=t):r;
            };
            want+=sf(i);
            affine+=floor_div(3*i-2+sf(2*i+3),7);
        }
        assert(sqrt_floor_sum(-41,59,d)==want);
        assert(floor_sum(-41,59,x*sqrt_expr(d))==want);
        assert(floor_sum(-41,59,(3*x-2+(2*x+3)*sqrt_expr(d))/7)==affine);
    }
    // Consecutive Pell approximations near the largest x in the box.
    for(ll i:{1LL,2LL,5LL,12LL,169LL,470832LL,543339720LL,1000000000LL}) {
        Z t=isqrt(Z(i)*i*2);
        assert(sqrt_floor_sum(i,i+1,2)==t);
        assert(count_points(y<=root*x,{i,i,1,2000000000})==t);
    }
    for(auto [n,d,answer]:std::vector<std::array<ll,3>>{
            {3,2,7},{1,1,1},{27,44,2494},{98451415,98024157,491362497},
            {1000000000,1000000000,471707364}}) {
        Box box(1,n,1,31623*n);
        Z v=sqrt_floor_sum(1,n+1,d);
        assert(v%998244353==answer);
        assert(floor_sum(1,n+1,sqrt_expr(d)*x)==v);
        assert(count_points(y<=sqrt_expr(d)*x,box)==v);
        assert(count_points(y*y<=d*x*x,box)==v);
    }
    // Exercise both count and moments with values outside signed 128 bits.
    const Z bigger=scale*scale*scale;
    assert(floor_sum(0,5,0,bigger,1)==bigger*5);
    assert(isqrt(bigger)==scale*1000000000);
    assert(bigger/scale==scale*scale && (-bigger)%scale==0);
    assert(floor_div(-bigger-1,scale)==-scale*scale-1);
    assert(count_points(bigger*x<=bigger*y,b)==count_points(x<=y,b));
    Z n=1000000000000000LL;
    auto big=sum_points(Region(true),{1,1000000000000000LL,1,1000000000000000LL});
    assert(big.count==n*n && big.sum_x==n*n*(n+1)/2 && big.sum_y==big.sum_x);
#ifndef EEZ_LATTICE_BIGINT
    assert(!bigger.fits128());
    try { (void)(bigger*bigger); assert(false); } catch(const std::overflow_error&) {}
    Z edge=1;
    for(int k=0;k<254;++k) edge*=2;
    Z low=-edge-edge, maximum=edge+(edge-1);
    assert(low/2==-edge && maximum/edge==1 && maximum%edge==edge-1);
    try { (void)(maximum+1); assert(false); } catch(const std::overflow_error&) {}
    try { (void)(low-1); assert(false); } catch(const std::overflow_error&) {}
    try { (void)(-low); assert(false); } catch(const std::overflow_error&) {}
    try { (void)(low/-1); assert(false); } catch(const std::overflow_error&) {}
#endif
    // The optimized half-plane path must agree for all orientations and boxes.
    for(int k=0;k<800;++k) {
        ll u=coeff(),v=coeff(),w=coeff();
        verify(u*x+v*y<=w,b,brute(b,[&](ll i,ll j){return u*i+v*j<=w;}));
    }
    for(int k=0;k<1500;++k) {
        ll u=coeff(),v=coeff(),w=coeff(),m=ll(rng()%100000)+1;
        ll l=-int(rng()%170),r=int(rng()%180)+1;
        Z want=0;
        for(ll i=l;i<r;++i) want+=floor_div(u*i*i+v*i+w,m);
        assert(quadratic_floor_sum(l,r,u,v,w,m)==want);
    }

    for(int k=0;k<120;++k) {
        ll a=1+rng()%9,c=1+rng()%9,d=rng()%24000;
        ll h=coeff(),j=coeff(),w=rng()%90,v=rng()%100;
        Box box(h-w,h+w,j-v,j+v);
        auto e=a*sq(x-h)+c*sq(y-j)<=d;
        auto ref=brute(box,[&](ll i,ll t){return a*(i-h)*(i-h)+c*(t-j)*(t-j)<=d;});
        verify(e,box,ref);
        if(k%8==0) verify(e,box,ref,Engine::curves);
    }
    // A negative x or y reverses the orientation of the rational line.
    for(ll a:{1,2,4,13}) for(ll d:{1,3,9}) for(ll i:{-1,1}) for(ll j:{-1,1}) {
        Box box(i<0?-41:0,i<0?0:41,j<0?-71:0,j<0?0:71);
        verify(d*y*y<=a*x*x,box,brute(box,[&](ll u,ll v){return d*v*v<=a*u*u;}));
    }
    // Both the fast strip search and its fallback must agree with direct sums.
    for(int k=0;k<30;++k) {
        ll den=1+ll(rng()%10000000),offset=ll(rng()%300)-150;
        auto f=[=](ll i){return Z(i)*i+offset*i+5;};
        Z want=0;
        for(ll i=-400;i<600;++i) want+=floor_div(f(i),den);
        assert(quadratic_floor_sum(-400,600,1,offset,5,den)==want);
    }

#ifndef EEZ_LATTICE_BIGINT
    // Deterministic smoke benchmark. Never gate on runner speed.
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
    measure("sqrt_floor_sum",[] {
        std::mt19937 r(555);
        Z z=0;
        for(int i=0;i<200000;++i) z+=sqrt_floor_sum(1,1000000001,r()%1000000000+1);
        return z;
    });
    measure("circle",[&] {
        return count_points(sq(x)+sq(y)<=1000000000000LL,{-1000000,1000000,-1000000,1000000});
    });
#endif
}
