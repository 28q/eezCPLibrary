#include "fast/geometry/WeightedBoxMaximumDepth.hpp"
#include <cstdlib>
#include <iostream>
#include <random>

using S=eez::fast::WeightedBoxMaximumDepth;
using W=S::Wide;
using I=S::Coordinate;
static W at(std::span<const S::Box> boxes,S::Point point){
    W score=0;
    for(const auto& b:boxes){
        bool found=true;
        for(int d=0;d<3;++d)found &= b.lower[d]<=point[d] && point[d]<b.upper[d];
        if(found)score+=b.weight;
    }
    return score;
}
static W brute(std::span<const S::Box> boxes){
    std::array<std::vector<I>,3> ends;
    for(const auto& b:boxes)for(int d=0;d<3;++d)ends[d].push_back(b.lower[d]);
    for(auto& a:ends){std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());}
    // Starts suffice only for nonnegative inputs. Signed removals can
    // increase the score, so add upper endpoints independently.
    for(const auto& b:boxes)for(int d=0;d<3;++d)ends[d].push_back(b.upper[d]);
    for(auto& a:ends){std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());}
    W ans=0;
    for(I x:ends[0])for(I y:ends[1])for(I z:ends[2])ans=std::max(ans,at(boxes,{x,y,z}));
    return ans;
}
static void check(std::span<const S::Box> boxes,W target){
    for(auto opt:{S::Options{}, S::Options{S::Backend::ActiveSections,0},
        S::Options{S::Backend::Slabs,0},S::Options{S::Backend::Slabs,1},
        S::Options{S::Backend::Slabs,3},S::Options{S::Backend::Slabs,17}}){
        const auto ans=S::solve(boxes,opt);
        if(ans.value!=target || at(boxes,ans.point)!=target)std::abort();
        if(!target && ans.point!=S::Point{std::numeric_limits<I>::max(),0,0})
            std::abort();
    }
}
int main(){
    constexpr I mn=std::numeric_limits<I>::min(),mx=std::numeric_limits<I>::max();
    std::mt19937_64 gen(49539);
    int tested=0;
    for(int i=0;i<4500;++i){
        std::vector<S::Box> boxes(gen()%13);
        for(auto& b:boxes){
            for(int d=0;d<3;++d){
                const auto sample=[&]()->I{
                    if(i%11==0 && gen()%2==0)return gen()%2?mn:mx;
                    return I(gen()%9)-4;
                };
                b.lower[d]=sample();b.upper[d]=sample();
                if(b.upper[d]<b.lower[d])std::swap(b.lower[d],b.upper[d]);
            }
            b.weight=i%9==0 && gen()%2==0?(gen()%2?mn:mx):I(gen()%45)-22;
        }
        const auto best=brute(boxes);
        check(boxes,best);++tested;
        if(i%9==0)for(int d=0;d<2;++d){
            for(auto& b:boxes){
                std::rotate(b.lower.begin(),b.lower.begin()+1,b.lower.end());
                std::rotate(b.upper.begin(),b.upper.begin()+1,b.upper.end());
            }
            check(boxes,best);++tested;
        }
    }
    for(auto boxes:{std::vector<S::Box>{},std::vector<S::Box>{{{mn,mn,mn},{mx,mx,mx},mn}},
        std::vector<S::Box>{{{mn,mn,mn},{mx,mx,mx},mx},{{mn,mn,mn},{mx,mx,mx},mx}},
        std::vector<S::Box>{{{-5,-5,-5},{0,5,5},2},{{0,-5,-5},{5,5,5},2}},
        std::vector<S::Box>{{{-5,-5,-5},{5,5,5},10},{{-5,-5,-5},{0,5,5},-8}}}){
        check(boxes,brute(boxes));++tested;
    }
    for(auto opt:{S::Options{},S::Options{S::Backend::ActiveSections,0},S::Options{S::Backend::Slabs,0}}){
        const std::vector<S::Box> invalid{{{0,0,1},{0,0,0},0}};
        try{(void)S::solve(invalid,opt);std::abort();}catch(const std::invalid_argument&){}
    }
    try{(void)S::solve({}, {S::Backend::Slabs,-1});std::abort();}catch(const std::invalid_argument&){}
    std::vector<S::Box> identical(6000,{{mn,mn,mn},{mx,mx,mx},mx});
    check(identical,W(mx)*6000);++tested;
    std::cout<<6*tested<<" exact maxima and witnesses, all four slab/block choices + sections + auto\n";
}
