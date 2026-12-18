#include "../daily/geometry/RectangleLineTransversal.hpp"
#include <array>
#include <cassert>
#include <random>

using namespace eez::daily;
using Boxes=std::vector<TransversalRectangle>;
using I=std::int64_t;

static std::array<IntPoint,4> corners(TransversalRectangle r) {
    return {r.low,IntPoint{r.low.x,r.high.y},r.high,IntPoint{r.high.x,r.low.y}};
}

static bool brute(const Boxes& box) {
    if (box.empty()) return true;
    std::vector<std::array<IntPoint,4>> points;
    std::vector<IntPoint> all;
    for (const auto r:box) {
        points.push_back(corners(r));
        all.insert(all.end(),points.back().begin(),points.back().end());
    }
    const auto works=[&](IntPoint a,IntPoint b) {
        if (a==b) return false;
        for (const auto& c:points) {
            bool below=false,above=false;
            for (const auto p:c) {
                const auto d=cross(a,b,p);
                below|=d<=0;
                above|=d>=0;
            }
            if (!below || !above) return false;
        }
        return true;
    };
    for (std::size_t i=0;i<all.size();++i) {
        const auto a=all[i];
        if (works(a,{a.x+1,a.y}) || works(a,{a.x,a.y+1})) return true;
        for (auto j=i+1;j<all.size();++j) if (works(a,all[j])) return true;
    }
    return false;
}

static void witness(const RectangleTransversalLine& line,const Boxes& boxes) {
    const auto [a,b,c]=line;
    assert(b>0 || (b==0 && a==1));
    assert(std::gcd(std::gcd(a,b),c)==1);
    for (const auto r:boxes) {
        auto v=corners(r);
        bool lo=false,hi=false;
        for (const auto p:v) {
            const I d=a*p.x+b*p.y+c;
            lo|=d<=0;
            hi|=d>=0;
        }
        assert(lo && hi);
    }
}

static void verify(const Boxes& box) {
    const auto got=rectangle_line_transversal(box);
    assert(got.has_value()==brute(box));
    if (got) witness(*got,box);
}

int main() {
    verify({});
    verify({ { {0,0},{0,0} }, { {2,1},{2,1} }, { {4,2},{4,2} } });
    verify({ { {0,0},{0,0} }, { {2,1},{2,1} }, { {4,1},{4,1} } });
    verify({ { {0,0},{0,0} }, { {0,3},{0,3} }, { {0,-2},{0,3} } });
    verify({ { {0,0},{1,1} }, { {2,0},{3,1} }, { {4,1},{5,4} } });
    constexpr auto b=1000000000LL;
    for (const I sign:{-1,1}) {
        const Boxes near{ { {b-1,-sign*b},{b-1,-sign*b} }, { {b,sign*b},{b,sign*b} } };
        const auto got=rectangle_line_transversal(near);
        assert(got && got->a==-sign*2*b && got->b==1);
        witness(*got,near);
        verify(near);
        verify({ { {-b,-sign},{-b,-sign} }, { {b,sign},{b,sign} }, { {0,0},{0,0} } });
    }
    bool threw=false;
    try { (void)rectangle_line_transversal(Boxes{ { {1,0},{0,0} } }); }
    catch (const std::invalid_argument&) { threw=true; }
    assert(threw);

    std::mt19937 rng(60751);
    for (int i=0;i<13400;++i) {
        Boxes q(rng()%12);
        const auto rand=[&](){ return I(int(rng()%17)-8)*(i%3==0 ? 125000000 : 1); };
        for (auto& z:q) {
            const auto a=rand(),b=rand(),c=rand(),d=rand();
            if (i%5==0) z={ {a,b},{a,b} };
            else if (i%5==1) z={ {a,std::min(b,d)},{a,std::max(b,d)} };
            else z={ {std::min(a,c),std::min(b,d)},{std::max(a,c),std::max(b,d)} };
        }
        verify(q);
    }
    Boxes many;
    for (I x=-90000;x<90000;++x) {
        const I y=-3*x+7;
        many.push_back({ {x,y},{x+2,y+1+x*x%11} });
    }
    const auto a=rectangle_line_transversal(many);
    assert(a);
    witness(*a,many);
}
