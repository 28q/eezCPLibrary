#include "../daily/geometry/PointMultisetCongruence.hpp"
#include <cassert>
#include <functional>
#include <random>
using namespace eez::daily;
using I=std::int64_t;
using Points=std::vector<IntPoint>;

bool oracle(const Points& a,const Points& b,bool reflections) {
    if (a.size()!=b.size()) return false;
    std::vector<std::size_t> ids(a.size());
    std::vector<bool> used(a.size());
    auto dfs=[&](auto&& self,std::size_t i)->bool {
        if (i==a.size()) return true;
        for (std::size_t j=0;j<b.size();++j) if (!used[j]) {
            bool ok=true;
            for (std::size_t k=0;k<i;++k)
                if (squared_distance(a[i],a[k])!=squared_distance(b[j],b[ids[k]])) ok=false;
            if (!reflections) for (std::size_t k=0;k<i;++k)
                for (auto l=k+1;l<i;++l)
                    if (orientation(a[k],a[l],a[i])!=orientation(b[ids[k]],b[ids[l]],b[j])) ok=false;
            if (!ok) continue;
            used[j]=true; ids[i]=j;
            if (self(self,i+1)) return true;
            used[j]=false;
        }
        return false;
    };
    return dfs(dfs,0);
}
void check(const Points& a,const Points& b,bool reflections) {
    const auto r=point_multiset_congruence(a,b,reflections);
    assert(bool(r)==oracle(a,b,reflections));
    if (!r) return;
    assert(!r->reflected || reflections);
    auto [p,q,u,v,mirror]=*r;
    const auto len=u.x*u.x+u.y*u.y;
    assert(len && v.x*v.x+v.y*v.y==len);
    Points got;
    for (auto x:a) {
        const I px=x.x-p.x,py=x.y-p.y;
        I dot=px*u.x+py*u.y,cross=py*u.x-px*u.y;
        if (mirror) cross=-cross;
        const auto dx=dot*v.x-cross*v.y,dy=dot*v.y+cross*v.x;
        assert(dx%len==0 && dy%len==0);
        got.push_back({q.x+dx/len,q.y+dy/len});
    }
    auto expected=b;
    std::sort(got.begin(),got.end()); std::sort(expected.begin(),expected.end());
    assert(got==expected);
}
int main() {
    const Points a1={{0,0},{0,1},{1,0}}, b1={{2,0},{3,0},{3,1}};
    const Points a2={{1,0},{1,1},{3,0}}, b2={{-1,0},{-1,1},{-3,0}};
    const Points a3={{0,0},{2,9},{10,-2},{-6,-7}};
    const Points a4={{10,5},{-9,3},{1,-5},{-6,-5},{6,9},{-9,0}};
    const Points b4={{-7,-10},{-10,-5},{5,4},{9,0},{0,-10},{-10,-2}};
    assert(point_multiset_congruence(a1,b1) && !point_multiset_congruence(a2,b2));
    assert(point_multiset_congruence(a3,a3) && point_multiset_congruence(a4,b4));
    check(a2,b2,true);
    std::mt19937 rng(23401);
    for (int t=0;t<4500;++t) {
        Points a(rng()%8),b(a.size());
        for (auto& x:a) x={5*(int(rng()%5)-2),5*(int(rng()%5)-2)};
        if (t%3==0) for (auto& x:b) x={int(rng()%11)-5,int(rng()%11)-5};
        else for (std::size_t i=0;i<a.size();++i) {
            auto x=a[i].x,y=a[i].y;
            if (t%3==1) y=-y;
            b[i]={(3*x-4*y)/5+1,(4*x+3*y)/5-2};
        }
        std::shuffle(a.begin(),a.end(),rng);
        std::shuffle(b.begin(),b.end(),rng);
        check(a,b,false); check(a,b,true);
    }
    constexpr I L=1000000000;
    const Points extreme={{-L,-L},{-L,L},{L,L},{0,1},{0,1}};
    auto rot=extreme;
    for (auto& p:rot) p={-p.y,p.x};
    assert(point_multiset_congruence(extreme,rot));
    rot.back()={0,0};
    assert(!point_multiset_congruence(extreme,rot,true));
    const Points invalid={{L+1,0}};
    try { point_multiset_congruence(invalid,invalid); assert(false); }
    catch (const std::out_of_range&) {}
}
