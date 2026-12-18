#include "../daily/string/LocalAffineAlignment.hpp"
#include <cassert>
#include <random>
#include <string>

using namespace eez::daily;
using I=std::int64_t;
using Id=std::size_t;

template<class Score>
static I brute(std::string_view a,std::string_view b,Score pair,LocalAffineGaps g) {
    I best=0;
    const auto visit=[&](auto&& self,Id i,Id j,int last,I score)->void {
        best=std::max(best,score);
        if (i<a.size() && j<b.size()) self(self,i+1,j+1,0,score+pair(a[i],b[j]));
        if (i<a.size()) self(self,i+1,j,1,score-(last==1 ? g.first_extend : g.first_open));
        if (j<b.size()) self(self,i,j+1,2,score-(last==2 ? g.second_extend : g.second_open));
    };
    for (Id i=0;i<=a.size();++i)
        for (Id j=0;j<=b.size();++j) visit(visit,i,j,-1,0);
    return best;
}

template<class Score>
static void verify(std::string_view a,std::string_view b,Score pair,LocalAffineGaps g) {
    const auto got=local_affine_alignment(a,b,pair,g);
    const auto rolled=local_affine_alignment(a,b,pair,g,false);
    assert(got.score==brute(a,b,pair,g) && got.score==rolled.score);
    assert(got.first_range==rolled.first_range && got.second_range==rolled.second_range && rolled.columns.empty());
    const auto [as,ae]=got.first_range;
    const auto [bs,be]=got.second_range;
    Id i=as,j=bs;
    I score=0;
    int previous=-1;
    for (const auto type:got.columns) {
        const int t=static_cast<int>(type);
        if (type==AlignmentColumn::pair) {
            assert(i<a.size() && j<b.size());
            score+=pair(a[i++],b[j++]);
        } else if (type==AlignmentColumn::first_only) {
            ++i;
            score-=previous==t ? g.first_extend : g.first_open;
        } else {
            ++j;
            score-=previous==t ? g.second_extend : g.second_open;
        }
        previous=t;
    }
    assert(i==ae && j==be && ae<=a.size() && be<=b.size() && score==got.score);
    if (!score) assert(!ae && !be && got.columns.empty());
}

int main() {
    const auto a=local_affine_alignment("xxABC","ABCyy");
    assert(a.score==6 && a.first_range==std::make_pair(Id(2),Id(5)) &&
           a.second_range==std::make_pair(Id(0),Id(3)));
    const auto gaps=LocalAffineGaps{1,0,7,6};
    const auto b=local_affine_alignment("aXXXb","ab",LocalAffineScore{5,-6},gaps);
    assert(b.score==9 && b.columns.size()==5);
    verify("aXXXb","ab",LocalAffineScore{5,-6},gaps);
    verify("","",LocalAffineScore{5,-6},gaps);
    verify("","abc",LocalAffineScore{5,-6},gaps);
    verify("aaa","aaa",LocalAffineScore{-1,-2},gaps);
    verify("axxxa","ayyyya",LocalAffineScore{100,-900},{1,1,1,1});

    std::mt19937 rng(63272);
    for (int t=0;t<9500;++t) {
        std::string a(rng()%7,'a'),b(rng()%7,'a');
        for (auto& c:a) c+=rng()%4;
        for (auto& c:b) c+=rng()%4;
        std::array<I,16> weights{};
        for (auto& w:weights)
            w=t%7 ? I(rng()%17)-8 : (I(rng()%3)-1)*1000000000000LL;
        const auto del=[&]() -> I {return t%7 ? rng()%9 : I(rng()%2)*1000000000000LL;};
        verify(a,b,[&](unsigned char x,unsigned char y){return weights[4*(x-'a')+(y-'a')];},
               {del(),del(),del(),del()});
    }
    bool caught=false;
    try { (void)local_affine_alignment("a","b",LocalAffineScore{},LocalAffineGaps{-1,0,0,0}); }
    catch(const std::invalid_argument&) { caught=true; }
    assert(caught);
    caught=false;
    try { (void)local_affine_alignment("a","b",[](unsigned char,unsigned char){return ~std::uint64_t(0);}); }
    catch(const std::invalid_argument&) { caught=true; }
    assert(caught);
    const std::string x(1500,'a'),y(1400,'a');
    const auto stress=local_affine_alignment(x,y,LocalAffineScore{1000000000000LL,0},{},false);
    assert(stress.score==1400000000000000LL && stress.columns.empty());
}
