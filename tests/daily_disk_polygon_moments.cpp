#include "../daily/geometry/DiskPolygonMoments.hpp"
#include "../daily/geometry/ConvexHull.hpp"
#include "../daily/geometry/PolygonMassProperties.hpp"
#include <cassert>
#include <random>
#include <vector>

using namespace eez::daily;
using namespace eez::daily::planar;
using Poly=std::vector<Point>;
using Moment=std::array<long double,6>;
constexpr auto pi=std::numbers::pi_v<long double>;

static void near(long double a,long double b,long double tol=5e-10L) {
    assert(std::isfinite(a) && std::abs(a-b)<=tol*std::max({1.0L,std::abs(a),std::abs(b)}));
}

// Integrate horizontal slices with Gaussian quadrature. Split y at polygon vertices
// and at every segment/circle intersection (computed independently by a quadratic).
static Moment slices(const Poly& p) {
    Moment out{};
    if (p.size()<3) return out;
    std::vector<long double> cuts{-1,1};
    for (std::size_t i=0,j=p.size()-1;i<p.size();j=i++) {
        const auto a=p[j],b=p[i],u=b-a;
        if (std::abs(b.imag())<1) cuts.push_back(b.imag());
        const auto A=std::norm(u), B=2*dot(a,u), C=std::norm(a)-1, disc=B*B-4*A*C;
        if (A!=0 && disc>0) {
            for (const auto k : {(-B-std::sqrt(disc))/(2*A),(-B+std::sqrt(disc))/(2*A)}) {
                if (k>0 && k<1) {
                    const auto y=(a+k*u).imag();
                    if (std::abs(y)<1) cuts.push_back(y);
                }
            }
        }
    }
    std::sort(cuts.begin(),cuts.end());
    constexpr long double node[]{0.18343464249564980494L,0.52553240991632898582L,
        0.79666647741362673959L,0.96028985649753623168L};
    constexpr long double weight[]{0.36268378337836198297L,0.31370664587788728734L,
        0.22238103445337447054L,0.10122853629037625915L};
    std::vector<long double> intersections;
    for (std::size_t c=1;c<cuts.size();++c) {
        const auto start=std::asin(cuts[c-1]),end=std::asin(cuts[c]);
        for (int step=0;step<3;++step) {
            const auto half=(end-start)/6;
            const auto mid=start+(2*step+1)*half;
            for (int i=0;i<4;++i) for (int sign:{-1,1}) {
                const auto t=mid+sign*half*node[i], y=std::sin(t), width=std::cos(t);
                intersections.clear();
                for (std::size_t a=0,b=p.size()-1;a<p.size();b=a++) {
                    const auto u=p[a],v=p[b];
                    if ((u.imag()>y)!=(v.imag()>y))
                        intersections.push_back(u.real()+(v.real()-u.real())*(y-u.imag())/(v.imag()-u.imag()));
                }
                std::sort(intersections.begin(),intersections.end());
                for (std::size_t j=0;j+1<intersections.size();j+=2) {
                    const auto l=std::max(-width,intersections[j]),r=std::min(width,intersections[j+1]);
                    if (l>=r) continue;
                    const auto dy=weight[i]*half*width, a=r-l, mx=(r*r-l*l)/2, xx=(r*r*r-l*l*l)/3;
                    const Moment values{a,mx,a*y,xx,mx*y,a*y*y};
                    for (std::size_t k=0;k<out.size();++k) out[k]+=dy*values[k];
                }
            }
        }
    }
    return out;
}
static void verify(const Poly& p) {
    const auto r=disk_polygon_moments(p,{0,0},1);
    const auto want=slices(p);
    const Point mom=r.centroid ? *r.centroid*r.area : Point{};
    const Moment actual{r.area,mom.real(),mom.imag(),r.xx,r.xy,r.yy};
    for (std::size_t k=0;k<actual.size();++k) near(actual[k],want[k]);
}

int main() {
    const Poly enclosing{ {-9,-9},{9,-9},{9,9},{-9,9} };
    const auto full=disk_polygon_moments(enclosing,{2,3},2);
    near(full.area,4*pi);
    assert(full.centroid && *full.centroid==Point(2,3));
    near(full.xx,4*pi); near(full.yy,4*pi); near(full.xy,0);
    const Poly upper{ {-4,0},{4,0},{4,4},{-4,4} };
    const auto half=disk_polygon_moments(upper,{0,0},1);
    near(half.area,pi/2); near(half.xx,pi/8); near(half.yy,pi/8);
    near(half.centroid->imag(),4/(3*pi)); near(half.xy,0);
    const Poly quarter{ {0,0},{4,0},{4,4},{0,4} };
    const auto one=disk_polygon_moments(quarter,{0,0},1);
    near(one.area,pi/4); near(one.xx,pi/16); near(one.yy,pi/16); near(one.xy,1.0L/8);
    near(one.centroid->real(),4/(3*pi)); near(one.centroid->imag(),4/(3*pi));

    const Poly inside{ {-0.1L,-0.2L},{0.5L,0.1L},{0.7L,0.4L},{-0.3L,0.6L} };
    const auto m=disk_polygon_moments(inside,{0,0},1);
    const auto ref=polygon_mass_properties(inside);
    near(m.area,ref.area);near(m.centroid->real(),ref.centroid.real());near(m.centroid->imag(),ref.centroid.imag());
    near(m.xx,ref.xx+ref.area*ref.centroid.real()*ref.centroid.real());
    near(m.xy,ref.xy+ref.area*ref.centroid.real()*ref.centroid.imag());
    near(m.yy,ref.yy+ref.area*ref.centroid.imag()*ref.centroid.imag());
    const Poly tangent{ {1,-2},{3,-2},{3,2},{1,2} };
    const auto none=disk_polygon_moments(tangent,{0,0},1);
    assert(!none.centroid && none.area==0 && none.xx==0 && none.xy==0 && none.yy==0);
    verify(tangent);
    verify({ {-1.1L,-1.1L},{0.4L,-1.1L},{0.4L,0.2L},{0,0.2L},{0,1.1L},{-1.1L,1.1L} });
    bool caught=false;
    try { (void)disk_polygon_moments({}, {0,0},-1); } catch(const std::invalid_argument&) { caught=true; }
    assert(caught);

    const Poly concave{ {-2,-2},{2,-2},{2,2},{0.4L,2},{0.4L,-1},{-0.4L,-1},{-0.4L,2},{-2,2} };
    std::mt19937 rng(622702);
    for (int t=0;t<4100;++t) {
        Poly p;
        const Point bias{(int(rng()%41)-20)/13.0L,(int(rng()%41)-20)/13.0L};
        if (t%3==0) {
            const auto angle=(rng()%361)*pi/180, scale=(5+rng()%24)/13.0L;
            for (auto x:concave) p.push_back(bias+x*std::polar(scale,angle));
        } else {
            std::vector<IntPoint> cloud(2+rng()%19);
            for (auto& q:cloud) q={int(rng()%81)-40,int(rng()%81)-40};
            for (auto v:convex_hull(cloud)) p.push_back(bias+Point(v.x/17.0L,v.y/17.0L));
        }
        if (t%2) std::reverse(p.begin(),p.end());
        verify(p);
    }
    Poly dense;
    for (int i=0;i<100000;++i) dense.push_back(std::polar(2.0L,2*pi*i/100000));
    const auto all=disk_polygon_moments(dense,{0,0},1);
    near(all.area,pi);near(all.xx,pi/4);
}
