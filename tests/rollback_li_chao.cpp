#include "../daily/data-structure/RollbackLiChao.hpp"

#include <cassert>
#include <climits>
#include <random>

using Hull=eez::daily::RollbackLiChao;
using C=Hull::Coord;
using W=Hull::Wide;
struct Added { Hull::Line line; bool full; C l,r; };

int main() {
    std::mt19937_64 rng(876431);
    for(bool max:{false,true}) for(int t=0;t<550;++t) {
        std::vector<C> coords{LLONG_MIN,LLONG_MAX,0,0};
        for(unsigned i=rng()%33;i--;) coords.push_back(int(rng()%130)-65);
        Hull hull(coords,max);
        std::vector<Added> all;
        std::vector<std::pair<std::size_t,std::size_t>> rollback;
        for(int i=0;i<155;++i) {
            auto choice=rng()%16;
            if(choice==0) { hull.commit(); rollback.clear(); }
            else if(choice<4) rollback.emplace_back(hull.snapshot(),all.size());
            else if(choice<7 && !rollback.empty()) {
                auto k=rng()%rollback.size();
                hull.rollback(rollback[k].first);
                all.resize(rollback[k].second);
                rollback.resize(k+1);
            } else if(choice>=8) {
                C l=int(rng()%230)-115,r=int(rng()%230)-115;
                if(l>r)std::swap(l,r);
                if(i%9==0) l=LLONG_MIN;
                if(i%7==0) r=LLONG_MAX;
                Hull::Line line{int(rng()%13)-6,int(rng()%21)-10,int(rng()%12)-6};
                if(i%17==0) line.slope=rng()%2?LLONG_MIN:LLONG_MAX;
                if(i%19==0) line.intercept=rng()%2?LLONG_MIN:LLONG_MAX;
                bool full=choice%3==0;
                if(full) hull.add_line(line); else hull.add_segment(l,r,line);
                all.push_back({line,full,l,r});
            }
            for(int j=0;j<5;++j) {
                C at=coords[rng()%coords.size()];
                std::optional<Hull::Answer> ref;
                for(auto [line,full,l,r]:all) if(full || (l<=at && at<r)) {
                    W val=W(line.slope)*at+line.intercept;
                    if(!ref || (val==ref->value ? line.id<ref->id :
                                max ? val>ref->value : val<ref->value))
                        ref=Hull::Answer{val,line.id};
                }
                auto got=hull.query(at);
                assert(bool(got)==bool(ref));
                if(got) assert(got->value==ref->value && got->id==ref->id);
            }
        }
    }
    Hull bounds({LLONG_MIN,LLONG_MAX});
    const W hi=W(1)<<126;
    bounds.add_line({LLONG_MIN,LLONG_MAX,9});
    assert(bounds.query(LLONG_MIN)->value==hi+LLONG_MAX);
    bounds.add_line({LLONG_MIN,LLONG_MAX,2});
    assert(bounds.query(LLONG_MIN)->id==2);
    bounds.add_segment(LLONG_MIN,LLONG_MAX,{0,0,-4});
    assert(bounds.query(LLONG_MIN)->value==0 && bounds.query(LLONG_MAX)->id==2);
    bounds.commit();
    assert(bounds.snapshot()==0 && bounds.query(LLONG_MIN)->value==0);
    bool invalid=false;
    try {bounds.query(0);} catch(const std::out_of_range&) {invalid=true;}
    assert(invalid);
    invalid=false;
    try {bounds.add_segment(2,1,{0,0,0});}
    catch(const std::invalid_argument&) {invalid=true;}
    assert(invalid);
    invalid=false;
    try {bounds.rollback(1);} catch(const std::out_of_range&) {invalid=true;}
    assert(invalid);
    Hull empty({});
    empty.add_line({0,0,0}); empty.add_segment(0,1,{0,0,0});
    assert(empty.snapshot()==0);
}
