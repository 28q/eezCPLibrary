#include "../daily/geometry/HalfPlanePolygon.hpp"
#include "../daily/geometry/LargestInscribedDisk.hpp"
#include "../daily/geometry/MonotonePolygonIndex.hpp"
#include "../daily/geometry/PlanarRigidAlignment.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <numbers>
#include <numeric>
#include <random>
#include <tuple>
#include <vector>

using namespace eez::daily;
using namespace eez::daily::planar;
using I=std::int64_t;

static bool near(long double x,long double y,long double eps=1e-10L){
    return std::abs(x-y)<=eps*std::max({1.L,std::abs(x),std::abs(y)});
}

static std::vector<std::tuple<I,I,I>> half_oracle(const std::vector<HalfPlaneBound>& raw,HalfPlaneBox box){
    auto h=raw;
    h.insert(h.end(),{{1,0,box.xr},{-1,0,-box.xl},{0,1,box.yr},{0,-1,-box.yl}});
    std::vector<std::tuple<I,I,I>> out;
    for(std::size_t i=0;i<h.size();++i)for(std::size_t j=0;j<i;++j){
        auto [a,b,c]=h[i];auto [d,e,f]=h[j];
        auto den=a*e-b*d,x=c*e-b*f,y=a*f-c*d;
        if(!den)continue;
        if(den<0){den=-den;x=-x;y=-y;}
        bool ok=true;
        for(auto [a,b,c]:h)ok&=a*x+b*y<=c*den;
        if(ok){auto g=std::gcd(std::gcd(x,y),den);out.emplace_back(x/g,y/g,den/g);}
    }
    std::sort(out.begin(),out.end());
    out.erase(std::unique(out.begin(),out.end()),out.end());
    if(out.size()<3)return {};
    auto [x,y,d]=out[0];auto [u,v,e]=out[1];
    bool interior=false;
    for(auto [a,b,c]:out)interior|=(x*e-u*d)*(y*c-b*d)!=(y*e-v*d)*(x*c-a*d);
    if(!interior)return {};
    return out;
}

static void halfplanes(std::mt19937& rng){
    const HalfPlaneBox box{-16,16,-17,17};
    for(int z=0;z<24'000;++z){
        std::vector<HalfPlaneBound> p;
        auto n=rng()%21;
        while(p.size()<n){
            int a=int(rng()%11)-5,b=int(rng()%11)-5,c=int(rng()%81)-40;
            if(!a&&!b)continue;
            if(z%5==0)c=std::abs(c);
            if(z%9==0)c=c%5+2;
            p.push_back({a,b,c});
            if(rng()%11==0){p.push_back({2*a,2*b,2*c});}
        }
        auto q=half_plane_polygon(box,p);
        std::vector<std::tuple<I,I,I>> actual;
        for(auto a:q)actual.emplace_back(a.x,a.y,a.denominator);
        std::sort(actual.begin(),actual.end());
        assert(half_oracle(p,box)==actual);
    }
    constexpr I b=1'000'000;
    const HalfPlaneBox wide{-b,b,-b,b};
    std::vector<HalfPlaneBound> h{{b,b-1,b},{-b,-b+1,-b}};
    assert(half_plane_polygon(wide,h).empty());
    h.pop_back();
    auto q=half_plane_polygon(wide,h);
    assert(q.size()>=3);
    for(auto v:q)assert(b*v.x+(b-1)*v.y<=b*v.denominator);
}

static void monotone(std::mt19937& rng){
    for(int z=0;z<3400;++z){
        int n=2+rng()%16;
        std::vector<IntPoint> p;
        int y=-2-int(rng()%10);
        p.push_back({0,y});
        for(int i=1;i<n;++i){
            p.push_back({i,y});
            if(i+1==n)break;
            int next=-2-int(rng()%10);
            if(y!=next){p.push_back({i,next});y=next;}
        }
        y=2+int(rng()%10);
        p.push_back({n-1,y});
        for(int i=n-1;i-->0;){
            p.push_back({i,y});
            if(i==0)break;
            int next=2+int(rng()%10);
            if(y!=next){p.push_back({i,next});y=next;}
        }
        std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());
        if(rng()%2)std::reverse(p.begin(),p.end());
        MonotonePolygonIndex index(p);
        for(int x=-1;x<=n;++x)for(int y=-13;y<=13;++y)
            assert(index.locate({x,y})==polygon_location(p,{x,y}));
        for(auto& q:p){q.x*=2;q.y*=2;}
        MonotonePolygonIndex doubled(p);
        for(int i=-1;i<=n*2;++i){
            IntPoint q{i,int(rng()%71)-35};
            assert(doubled.locate(q)==polygon_location(p,q));
        }
    }
}

static long double sampled_error(const std::vector<PlanarAlignmentPair>& p,Point r,bool flip){
    long double w=0;Point shift{};
    for(auto [a,b,x]:p){shift+=(b-r*(flip?std::conj(a):a))*x;w+=x;}
    if(w==0)return 0;
    shift/=w;
    long double f=0;
    for(auto [a,b,x]:p)f+=x*std::norm(b-(r*(flip?std::conj(a):a)+shift));
    return f;
}
static void alignment(std::mt19937& rng){
    constexpr auto pi=std::numbers::pi_v<long double>;
    for(int rep=0;rep<4400;++rep){
        auto ang=2*pi*(rng()%2048)/2048;
        Point r(std::cos(ang),std::sin(ang)),t(int(rng()%200)-100,int(rng()%200)-100);
        bool flip=rng()%2;
        std::vector<PlanarAlignmentPair> pairs(3+rng()%20);
        for(auto& q:pairs){
            Point a(int(rng()%201)-100,int(rng()%201)-100);
            q={a,r*(flip?std::conj(a):a)+t,1.L+rng()%8};
        }
        auto got=planar_rigid_alignment(pairs,true);
        assert(got.weighted_squared_error<1e-14L);
        for(auto [a,b,w]:pairs){(void)w;assert(std::abs(got.apply(a)-b)<1e-9L);}
        if(rep%10)continue;
        for(auto& q:pairs)q.target+=Point(int(rng()%17)-8,int(rng()%17)-8);
        got=planar_rigid_alignment(pairs,true);
        long double error=0;
        for(auto [a,b,w]:pairs)error+=w*std::norm(got.apply(a)-b);
        assert(near(error,got.weighted_squared_error));
        for(int i=0;i<128;++i){
            auto x=2*pi*i/128;
            auto u=Point(std::cos(x),std::sin(x));
            for(bool f:{false,true})assert(error<=sampled_error(pairs,u,f)+1e-8L);
        }
    }
    const std::vector<PlanarAlignmentPair> a{{{1e10L,1e10L},{1,0},0},{{1,2},{3,4},0}};
    assert(planar_rigid_alignment(a).apply({4,5})==Point(4,5));
}

static void inscribed(std::mt19937& rng){
    for(int z=0;z<220;++z){
        long double a=2+rng()%31,b=2+rng()%32;
        long double dx=int(rng()%101)-50,dy=int(rng()%101)-50;
        auto angle=(rng()%3072)/512.L;
        Point r(std::cos(angle),std::sin(angle)),t(dx,dy);
        std::vector<Point> p{{0,0},{a,0},{a,b},{0,b}};
        for(auto& q:p)q=q*r+t;
        if(rng()%2)std::reverse(p.begin(),p.end());
        auto got=largest_inscribed_disk(p,1e-2L,250000);
        auto ref=std::min(a,b)/2;
        assert(got.converged&&got.radius<=ref+1e-8L&&ref<=got.upper_estimate+1e-8L);
        assert(ref-got.radius<=1.001e-2L);
    }
    const std::vector<Point> shape{{0,0},{10,0},{10,2},{2,2},{2,10},{0,10}};
    auto got=largest_inscribed_disk(shape,1e-7L);
    const auto ref=2*(2-std::sqrt(2.L));
    assert(got.converged&&got.radius<=ref+1e-8L&&ref<=got.upper_estimate+1e-8L);
    auto coarse=largest_inscribed_disk(shape,1e-8L,1);
    assert(!coarse.converged&&coarse.evaluated_cells==1&&coarse.radius<=ref&&ref<=coarse.upper_estimate);
}
int main(){
    std::mt19937 rng(836215);
    halfplanes(rng);monotone(rng);alignment(rng);inscribed(rng);
}
