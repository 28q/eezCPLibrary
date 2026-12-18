#include "../daily/geometry/MinimumCostPolygonTriangulation.hpp"
#include "../daily/geometry/ConvexHull.hpp"
#include <bit>
#include <cassert>
#include <functional>
#include <random>

using namespace eez::daily;
using I=std::int64_t;
using Id=std::size_t;
using Polygon=std::vector<IntPoint>;
using Opt=std::optional<I>;
using Costs=std::vector<std::vector<Opt>>;

static I area2(const Polygon& p) {
    I sum=0;
    for (Id i=0;i<p.size();++i) {
        const auto a=p[i],b=p[(i+1)%p.size()];
        sum+=a.x*b.y-a.y*b.x;
    }
    return sum;
}

static bool edge(Id a,Id b,Id n) {return (a+1)%n==b || (b+1)%n==a;}

static Opt brute(const Polygon& p,const Costs& w) {
    const Id n=p.size();
    const unsigned all=(1U<<n)-1;
    const bool ccw=area2(p)>0;
    const auto left=[&](IntPoint a,IntPoint b,IntPoint c) {
        const auto v=cross(a,b,c);
        return ccw ? v : -v;
    };
    std::vector<Opt> memo(all+1);
    std::vector<bool> computed(all+1);
    const auto visit=[&](auto&& self,unsigned mask)->Opt {
        if (computed[mask]) return memo[mask];
        computed[mask]=true;
        std::vector<Id> ring;
        for (Id i=0;i<n;++i) if ((mask>>i)&1U) ring.push_back(i);
        const Id k=ring.size();
        auto& best=memo[mask];
        if (k==3) {
            if (left(p[ring[0]],p[ring[1]],p[ring[2]])>0) best=0;
            return best;
        }
        for (Id j=0;j<k;++j) {
            const auto a=ring[(j+k-1)%k],b=ring[j],c=ring[(j+1)%k];
            if (left(p[a],p[b],p[c])<=0) continue;
            if (std::any_of(ring.begin(),ring.end(),[&](Id x) {
                return x!=a && x!=b && x!=c && left(p[a],p[b],p[x])>=0 &&
                    left(p[b],p[c],p[x])>=0 && left(p[c],p[a],p[x])>=0;
            })) continue;
            const Opt d=edge(a,c,n) ? Opt(0) : w[std::min(a,c)][std::max(a,c)];
            if (!d) continue;
            const auto z=self(self,mask^(1U<<b));
            if (z && (!best || *z+*d<*best)) best=*z+*d;
        }
        return best;
    };
    return visit(visit,all);
}

static void verify(const Polygon& p,const Costs& w) {
    const auto n=p.size();
    const auto got=minimum_cost_polygon_triangulation(p,[&](Id i,Id j) {
        assert(i<j && !edge(i,j,n));return w[i][j];
    });
    const auto want=brute(p,w);
    assert(got.has_value()==want.has_value());
    if (!got) return;
    assert(got->cost==*want && got->triangles.size()==n-2 && got->diagonals.size()==n-3);
    std::vector<std::vector<unsigned>> used(n,std::vector<unsigned>(n));
    I area=0,cost=0;
    for (const auto t:got->triangles) {
        for (const auto i:t) assert(i<n);
        const auto v=cross(p[t[0]],p[t[1]],p[t[2]]);
        assert(v>0);
        area+=v;
        for (unsigned i=0;i<3;++i) {
            const auto a=t[i],b=t[(i+1)%3];
            ++used[std::min(a,b)][std::max(a,b)];
        }
    }
    assert(area==std::abs(area2(p)));
    for (const auto& [a,b]:got->diagonals) {
        assert(a<b && b<n && !edge(a,b,n) && used[a][b]==2 && w[a][b]);
        cost+=*w[a][b];
        used[a][b]=0;
    }
    assert(cost==got->cost);
    for (Id i=0;i<n;++i) for (Id j=i+1;j<n;++j) assert(used[i][j]==unsigned(edge(i,j,n)));
}

static Costs costs(Id n,std::mt19937& rng,bool all) {
    Costs w(n,std::vector<Opt>(n));
    for (Id i=0;i<n;++i) for (Id j=i+1;j<n;++j)
        if (all || rng()%4!=0) w[i][j]=(I(rng()%21)-10)*100000000000LL;
    return w;
}

int main() {
    std::mt19937 rng(70277);
    const Polygon square{{0,0},{4,0},{4,4},{0,4}};
    verify(square,costs(4,rng,true));
    verify(square,Costs(4,std::vector<Opt>(4)));
    const Polygon weak{{-3,-3},{0,-3},{3,-3},{3,3},{0,3},{-3,3}};
    verify(weak,costs(weak.size(),rng,true));
    const Polygon concave{{0,0},{12,0},{12,12},{8,12},{8,4},{4,4},{4,12},{0,12}};
    verify(concave,costs(concave.size(),rng,true));
    const Polygon wide{{-500000000,-500000000},{500000000,-500000000},
        {500000000,500000000},{-500000000,500000000}};
    verify(wide,costs(wide.size(),rng,true));
    bool threw=false;
    try { (void)minimum_cost_polygon_triangulation(Polygon{{0,0},{3,3},{0,3},{3,0}},
            [](Id,Id){return 0;}); }
    catch(const std::invalid_argument&) {threw=true;}
    assert(threw);

    for (int t=0;t<5400;++t) {
        Polygon p;
        if (t%3) {
            const int m=2+rng()%4;
            for (int x=0;x<m;++x) p.push_back({x,-1-I(rng()%8)});
            for (int x=m;x-- >0;) p.push_back({x,1+I(rng()%8)});
        } else {
            p.resize(5+rng()%8);
            for (auto& z:p) z={int(rng()%21)-10,int(rng()%21)-10};
            p=convex_hull(p);
            if (p.size()<3) continue;
        }
        if (t%2) std::reverse(p.begin(),p.end());
        std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());
        verify(p,costs(p.size(),rng,t%7==0));
    }
}
