#include "../daily/geometry/WeightedManhattanMedian.hpp"
#include <cassert>
#include <random>

using namespace eez::daily::planar;

int main(){
    std::mt19937 g(29386);
    auto rnd=[&](int k){return int(g()%unsigned(k));};
    for(int it=0;it<8800;++it){
        std::vector<WeightedManhattanPoint> pts;
        const int n=rnd(15);
        for(int i=0;i<n;++i)pts.push_back({rnd(31)-15,rnd(31)-15,std::uint64_t(rnd(9))});
        int l=rnd(23)-11,r=l+rnd(19),b=rnd(23)-11,t=b+rnd(19);
        auto res=weighted_manhattan_median(pts,{l,r,b,t});
        auto value=[&](int x,int y){
            std::uint64_t ans=0;
            for(auto p:pts)ans+=p.weight*std::uint64_t(std::abs(p.x-x)+std::abs(p.y-y));
            return ans;
        };
        auto best=UINT64_MAX;
        for(int x=l;x<=r;++x)for(int y=b;y<=t;++y)best=std::min(best,value(x,y));
        assert(res.cost==best);
        auto c=res.minimizers;
        assert(l<=c.min_x&&c.min_x<=c.max_x&&c.max_x<=r);
        assert(b<=c.min_y&&c.min_y<=c.max_y&&c.max_y<=t);
        for(int x=l;x<=r;++x)for(int y=b;y<=t;++y)
            assert((value(x,y)==best)==(c.min_x<=x&&x<=c.max_x&&c.min_y<=y&&y<=c.max_y));
    }
    const std::vector<WeightedManhattanPoint> ends{{INT64_MIN,123,1},{INT64_MAX,123,1}};
    auto d=weighted_manhattan_median(ends);
    assert(d.cost==UINT64_MAX&&d.minimizers.min_x==INT64_MIN&&d.minimizers.max_x==INT64_MAX);
    d=weighted_manhattan_median(ends,{0,1,124,125});
    assert(!d.cost&&d.minimizers.min_x==0&&d.minimizers.max_x==1&&d.minimizers.min_y==124&&d.minimizers.max_y==124);
    d=weighted_manhattan_median(std::vector<WeightedManhattanPoint>{{13,-3,UINT64_MAX}});
    assert(d.cost==0&&d.minimizers.min_x==13&&d.minimizers.min_y==-3);
    d=weighted_manhattan_median(std::vector<WeightedManhattanPoint>{{13,13,UINT64_MAX}},{14,14,13,13});
    assert(d.cost==UINT64_MAX);
    d=weighted_manhattan_median(std::vector<WeightedManhattanPoint>{{1,2,0}});
    assert(d.cost==0&&d.minimizers.min_x==INT64_MIN&&d.minimizers.max_y==INT64_MAX);
    try{
        (void)weighted_manhattan_median(std::vector<WeightedManhattanPoint>{{0,0,UINT64_MAX},{1,1,1}});
        assert(false);
    }catch(const std::overflow_error&){}
    try{(void)weighted_manhattan_median({},{2,1});assert(false);}
    catch(const std::invalid_argument&){}
}
