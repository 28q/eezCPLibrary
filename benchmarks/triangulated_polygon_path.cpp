#include "../fast/geometry/TriangulatedPolygonPath.hpp"
#include "../daily/geometry/PolygonTriangulation.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <optional>
#include <string_view>
#include <vector>

using F=eez::fast::TriangulatedPolygonPath;
using P=F::Point;
using T=F::Triangle;
using Result=F::Path;
using Clock=std::chrono::steady_clock;
struct Strip { std::vector<P> polygon; std::vector<T> tr; P s,t; std::size_t sf,tf; };
static Strip fixture(int kind,int count,bool short_q) {
    const std::size_t n=count;
    Strip z;
    auto y=[&](std::size_t i)->int {
        if(kind==0) return 0;
        if(kind==1) return 10*(i%2);
        return int(17*(i*5381%7)+4*(i%2));
    };
    for(std::size_t i=0;i<n;++i) z.polygon.push_back({std::int64_t(4*i),y(i)});
    for(std::size_t i=n;i--;) z.polygon.push_back({std::int64_t(4*i),y(i)+2});
    for(std::size_t i=0;i+1<n;++i) {
        const auto rr=2*n-2-i, ll=rr+1;
        z.tr.push_back({i,i+1,rr});z.tr.push_back({i,rr,ll});
    }
    z.s={0,y(0)+1};z.sf=1;
    z.t=short_q ? P{0,y(0)+2} : P{std::int64_t(4*(n-1)),y(n-1)+1};
    z.tf=short_q ? 1 : z.tr.size()-2;
    return z;
}
static bool visible_in_fixture(P a,P b,const Strip& z) {
    // A strip is the linear interpolation of upper/lower chains at identical
    // x-breakpoints. A segment lies within it iff it does at all breakpoints
    // and endpoints. All witness vertices in this fixture are breakpoints.
    const long long n=static_cast<long long>(z.polygon.size()/2);
    if(a.x>b.x || a.x<0 || b.x>=4*n || a.x%4 || b.x%4) return false;
    for(long long i=a.x/4;i<=b.x/4;++i) {
        const auto &lo=z.polygon[i], &hi=z.polygon[2*n-1-i];
        if(a.x==b.x) {
            if(std::min(a.y,b.y)<lo.y||std::max(a.y,b.y)>hi.y) return false;
        } else {
            const auto dy=eez::daily::cross(a,b,lo), ey=eez::daily::cross(a,b,hi);
            if(dy>0||ey<0) return false;
        }
    }
    return true;
}
static void check_witness(const Result& ans,const Strip& z) {
    if(ans.points.empty()||ans.points.front()!=z.s||ans.points.back()!=z.t) std::abort();
    long double d=0;
    for(std::size_t i=1;i<ans.points.size();++i) {
        auto a=ans.points[i-1],b=ans.points[i];
        if(!visible_in_fixture(a,b,z)) std::abort();
        d+=std::hypot(static_cast<long double>(a.x-b.x),static_cast<long double>(a.y-b.y));
    }
    if(std::abs(d-ans.length)>1e-12L*(1+d)) std::abort();
}
static double ms(Clock::time_point a,Clock::time_point b) {
    return std::chrono::duration<double,std::milli>(b-a).count();
}
static double med(std::vector<double> x) {
    if(x.empty()) return -1;
    std::sort(x.begin(),x.end());return x[x.size()/2];
}
static void bench(std::string_view name,int kind,int n,bool short_q,bool old,bool ear) {
    const auto d=fixture(kind,n,short_q);
    std::vector<double> build,query,tot,face,daily,ear_build,ear_full,linear;
    std::size_t pieces=0;
    long double ans=-1;
    auto test=[&](const Result& v) {
        if(ans>=0 && std::abs(ans-v.length)>1e-12L*(1+ans)) std::abort();
        ans=v.length;check_witness(v,d);
    };
    for(int i=0;i<5;++i) {
        auto comparison=[&]{
            if(!old)return;
            const auto a=Clock::now();
            const auto v=eez::daily::shortest_path_in_simple_polygon(d.polygon,d.s,d.t);
            const auto b=Clock::now();
            if(!v)std::abort();
            daily.push_back(ms(a,b));test(*v);
        };
        if(i&1)comparison();
        const auto a=Clock::now();
        const F plan(d.polygon,d.tr);
        const auto b=Clock::now();
        const auto v=plan.shortest_path(d.s,d.t);
        const auto c=Clock::now();
        if(!v)std::abort();
        const auto preloc=plan.shortest_path(d.s,d.t,d.sf,d.tf);
        const auto e=Clock::now();
        build.push_back(ms(a,b));query.push_back(ms(b,c));tot.push_back(ms(a,c));face.push_back(ms(c,e));
        test(*v);test(preloc);pieces=v->points.size()-1;
        if(!(i&1))comparison();
        if(ear) {
            const auto initial=Clock::now();
            const auto tr=eez::daily::triangulate_simple_polygon(d.polygon);
            const auto a0=Clock::now();
            const F other(d.polygon,tr);
            const auto vv=other.shortest_path(d.s,d.t);
            const auto a1=Clock::now();
            if(!vv)std::abort();
            test(*vv);ear_build.push_back(ms(initial,a0));ear_full.push_back(ms(initial,a1));
        }
        const auto h=Clock::now();const bool direct=visible_in_fixture(d.s,d.t,d);const auto j=Clock::now();
        if(direct!=(pieces==1)) std::abort();
        linear.push_back(ms(h,j));
    }
    std::cout<<name<<" N="<<2*n<<" | legs "<<pieces<<" length "<<ans
        <<" | daily "<<med(daily)<<" ms | provided total "<<med(tot)<<" (build "<<med(build)
        <<", query "<<med(query)<<", known-faces query "<<med(face)<<") | ear "<<med(ear_build)
        <<" | ear+index/query "<<med(ear_full)<<" | fixture linear direct "<<med(linear)<<" ms\n";
}
int main() {
    std::cout<<std::fixed<<std::setprecision(6);
    bench("quadrilateral visible",0,2,false,true,true);
    bench("tiny nonvisible",1,3,false,true,true);
    bench("wide visible strip",0,160,false,true,true);
    bench("large strip same face",0,160,true,true,true);
    bench("zigzag",1,160,false,true,true);
    bench("uneven zigzag",2,160,false,true,true);
    bench("large zigzag",1,20000,false,false,false);
}
