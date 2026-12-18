#include "../daily/geometry/GridIslandStats.hpp"
#include "../daily/geometry/LineArrangementRegions.hpp"
#include "../daily/geometry/MaximumCollinearPoints.hpp"
#include "../daily/geometry/TriangleMeshTopology.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <map>
#include <random>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace eez::daily;
using Id=std::size_t;

static void mesh(std::mt19937& rng){
    for(int z=0;z<1800;++z){
        const Id h=5+rng()%9,w=5+rng()%12;
        const Id stride=w+1;
        std::vector<std::array<Id,3>> p;
        auto id=[&](Id r,Id c){return r*stride+c;};
        Id holes=0;
        for(Id i=0;i<h;++i)for(Id j=0;j<w;++j){
            if(i!=0&&j!=0&&i+1!=h&&j+1!=w&&i%2==1&&j%2==1&&rng()%3==0){++holes;continue;}
            auto a=id(i,j),b=id(i,j+1),c=id(i+1,j+1),d=id(i+1,j);
            if(rng()%2){p.push_back({a,b,c});p.push_back({a,c,d});}
            else{p.push_back({a,b,d});p.push_back({b,c,d});}
        }
        std::shuffle(p.begin(),p.end(),rng);
        for(auto& f:p)std::rotate(f.begin(),f.begin()+rng()%3,f.end());
        bool flip=rng()%2;
        if(flip)for(auto& f:p)std::swap(f[0],f[1]);
        auto q=triangle_mesh_topology((h+1)*stride,p);
        std::map<std::pair<Id,Id>,std::vector<std::pair<Id,Id>>> incidence;
        for(Id f=0;f<p.size();++f)for(Id k=0;k<3;++k){
            auto a=p[f][k],b=p[f][(k+1)%3];
            incidence[std::minmax(a,b)].emplace_back(f,k);
        }
        assert(q.edges.size()==incidence.size());
        Id edge=0;
        std::set<std::pair<Id,Id>> expected;
        for(const auto& [ab,sides]:incidence){
            auto e=q.edges[edge++];
            assert(e.first==ab.first&&e.second==ab.second);
            auto [f,k]=sides[0];
            assert(e.face0==f);
            if(sides.size()==2){
                auto [g,l]=sides[1];
                assert(e.face1==g&&q.face_neighbors[f][k]==g&&q.face_neighbors[g][l]==f);
            }else{
                assert(e.face1==TriangleMeshTopology::none&&q.face_neighbors[f][k]==e.face1);
                expected.emplace(p[f][k],p[f][(k+1)%3]);
            }
        }
        assert(q.boundary_loops.size()==holes+1);
        std::set<std::pair<Id,Id>> actual;
        std::int64_t area=0;
        for(const auto& r:q.boundary_loops)for(Id i=0;i<r.size();++i){
            auto u=r[i],v=r[(i+1)%r.size()];
            assert(actual.emplace(u,v).second);
            area+=std::int64_t(u%stride)*std::int64_t(v/stride)-std::int64_t(u/stride)*std::int64_t(v%stride);
        }
        assert(actual==expected&&area==std::int64_t(2*(h*w-holes))*(flip?-1:1));
    }
    const std::vector<std::array<Id,3>> tetra{{0,2,1},{0,1,3},{0,3,2},{1,2,3}};
    auto q=triangle_mesh_topology(4,tetra);
    assert(q.edges.size()==6&&q.boundary_loops.empty());
    // Two consistently oriented closed tetrahedra touch at vertex 0: bad vertex link.
    auto pinched=tetra;
    for(auto f:tetra){
        for(auto& v:f)if(v)v+=3;
        pinched.push_back(f);
    }
    auto rejected=[](Id n,const std::vector<std::array<Id,3>>& f){
        try{(void)triangle_mesh_topology(n,f);return false;}
        catch(const std::invalid_argument&){return true;}
    };
    assert(rejected(7,pinched));
    assert(rejected(4,{{0,1,2},{1,2,3}}));
    assert(rejected(4,{{0,1,2},{2,1,0}}));
}

static std::uint64_t arrangement_oracle(const std::vector<IntegerPlaneLine>& raw){
    std::vector<IntegerPlaneLine> p;
    for(auto x:raw){
        bool same=false;
        for(auto y:p) same|=x.a*y.b==x.b*y.a&&x.a*y.c==x.c*y.a&&x.b*y.c==x.c*y.b;
        if(!same)p.push_back(x);
    }
    std::set<std::pair<long double,long double>> points;
    for(Id i=0;i<p.size();++i)for(Id j=0;j<i;++j){
        auto [a,b,c]=p[i];auto [r,s,t]=p[j];
        auto d=a*s-b*r;
        if(d)points.emplace(static_cast<long double>(b*t-c*s)/d,
                            static_cast<long double>(c*r-a*t)/d);
    }
    std::uint64_t n=1+p.size();
    for(auto [x,y]:points){
        std::uint64_t k=0;
        for(auto f:p)k+=std::abs(f.a*x+f.b*y+f.c)<=1e-12L;
        assert(k>=2);n+=k-1;
    }
    return n;
}
static void arrangement(std::mt19937& rng){
    for(int z=0;z<4300;++z){
        std::vector<IntegerPlaneLine> p;
        std::size_t n=rng()%19;
        while(p.size()<n){
            int a=int(rng()%13)-6,b=int(rng()%13)-6,c=int(rng()%13)-6;
            if(a||b)p.push_back({a,b,c});
        }
        auto q=line_arrangement_regions(p);
        assert(q.total==arrangement_oracle(p));
        for(std::size_t i=n;i>0;--i){
            auto before=q.total-q.added[i-1];
            p.pop_back();
            assert(before==arrangement_oracle(p));
            q.total=before;
        }
    }
    constexpr auto z=1'000'000'000;
    const std::vector<IntegerPlaneLine> tall{{z,-z+1,-z},{z,-z+2,z},{-z,z-1,z},{0,1,-z}};
    auto q=line_arrangement_regions(tall);
    assert(q.total==7&&q.added[2]==0);
}

static void islands(std::mt19937& rng){
    for(int z=0;z<3400;++z){
        int n=rng()%14,m=rng()%14;
        std::vector<std::vector<bool>> a(n,std::vector<bool>(m));
        int density=rng()%10;
        for(auto& row:a)for(int j=0;j<m;++j)row[j]=int(rng()%10)<density;
        auto r=grid_island_stats(a);
        // Brute fixed-point reachability on each cell's component.
        std::set<int> visited;
        Id next=0;
        for(int i=0;i<n;++i)for(int j=0;j<m;++j){
            if(!a[i][j]){assert(r.labels[i][j]==GridIslandStats::none);continue;}
            if(visited.count(i*m+j))continue;
            std::set<int> c{i*m+j};
            while(true){
                auto s=c;
                for(auto v:s){
                    int x=v/m,y=v%m;
                    for(auto [dx,dy]:{std::pair{-1,0},std::pair{1,0},std::pair{0,-1},std::pair{0,1}}){
                        auto p=x+dx,q=y+dy;
                        if(0<=p&&p<n&&0<=q&&q<m&&a[p][q])c.insert(p*m+q);
                    }
                }
                if(s==c)break;
            }
            Id top=n,left=m,bottom=0,right=0;
            std::uint64_t inner=0;
            for(auto v:c){
                Id x=v/m,y=v%m;
                assert(r.labels[x][y]==next);
                top=std::min(top,x);left=std::min(left,y);
                bottom=std::max(bottom,x+1);right=std::max(right,y+1);
                if(y+1<Id(m))inner+=c.count(v+1);
                inner+=c.count(v+m);
            }
            assert(next<r.islands.size());
            auto got=r.islands[next++];
            assert(got.area==c.size()&&got.perimeter==4*c.size()-2*inner);
            assert(got.top==top&&got.left==left&&got.bottom==bottom&&got.right==right);
            visited.insert(c.begin(),c.end());
        }
        assert(r.islands.size()==next);
    }
}
static void collinear(std::mt19937& rng){
    for(int z=0;z<6000;++z){
        std::vector<IntPoint> p(rng()%23);
        for(auto& q:p)q={int(rng()%13)-6,z%7==0?0:int(rng()%13)-6};
        Id best=0;
        for(Id i=0;i<p.size();++i)for(Id j=0;j<p.size();++j){
            Id n=0;
            for(auto x:p)n+=p[i]==p[j]?x==p[i]:cross(p[i],p[j],x)==0;
            best=std::max(best,n);
        }
        auto q=maximum_collinear_points(p);
        assert(q.indices.size()==best&&std::is_sorted(q.indices.begin(),q.indices.end()));
        if(q.line){
            auto [i,j]=*q.line;
            assert(p[i]!=p[j]);
            for(auto k:q.indices)assert(cross(p[i],p[j],p[k])==0);
        }else if(!q.indices.empty())for(auto k:q.indices)assert(p[k]==p[q.indices.front()]);
    }
    constexpr std::int64_t l=1'000'000'000;
    const std::vector<IntPoint> p{{-l,l},{0,0},{l,-l},{l,l},{0,0}};
    assert(maximum_collinear_points(p).indices.size()==4);
}
int main(){
    std::mt19937 rng(125295);
    mesh(rng);arrangement(rng);islands(rng);collinear(rng);
}
