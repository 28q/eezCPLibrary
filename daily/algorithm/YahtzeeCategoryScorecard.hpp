#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/YahtzeeCategoryScorecard.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/YahtzeeCategoryScorecard.hpp.html
#include <algorithm>
#include <array>
#include <bit>
#include <numeric>
#include <stdexcept>

namespace eez::daily {
struct YahtzeeScorecard{std::array<unsigned,13> round{},score{};unsigned bonus=0,total=0;};
inline YahtzeeScorecard yahtzee_scorecard(const std::array<std::array<unsigned,5>,13>& rolls,bool five_is_full_house=true){
    std::array<std::array<unsigned,13>,13> pts{};for(unsigned i=0;i<13;++i){std::array<unsigned,7> c{};unsigned sum=0;
        for(auto x:rolls[i]){if(x<1||x>6)throw std::invalid_argument("die 1..6");++c[x];sum+=x;}
        unsigned mask=0,mx=0;bool two=false,three=false;for(unsigned x=1;x<=6;++x){pts[i][x-1]=x*c[x];if(c[x])mask|=1u<<(x-1);mx=std::max(mx,c[x]);two|=c[x]==2;three|=c[x]==3;}
        auto& p=pts[i];p[6]=sum;p[7]=mx>=3?sum:0;p[8]=mx>=4?sum:0;p[9]=mx==5?50:0;
        p[10]=((mask&15)==15||(mask&30)==30||(mask&60)==60)?25:0;p[11]=((mask&31)==31||(mask&62)==62)?35:0;p[12]=((two&&three)||(five_is_full_house&&mx==5))?40:0;}
    constexpr unsigned states=1u<<13;std::array<int,states>dp{};dp.fill(-1);dp[0]=0;std::array<unsigned char,states> choice{};
    for(unsigned s=0;s<states-1;++s){unsigned k=std::popcount(s);for(unsigned bits=(states-1)^s;bits;bits&=bits-1){unsigned r=std::countr_zero(bits),t=s|(1u<<r);int val=dp[s]+int(pts[r][k]);
            if(k==5&&val>=63)val+=35;
            if(val>dp[t]){dp[t]=val;choice[t]=static_cast<unsigned char>(r);}}}
    YahtzeeScorecard out;for(unsigned s=states-1,k=13;k;){auto r=choice[s];--k;out.round[k]=r;out.score[k]=pts[r][k];s^=1u<<r;}out.bonus=std::accumulate(out.score.begin(),out.score.begin()+6,0u)>=63?35:0;out.total=unsigned(dp.back());return out;
}
} // namespace eez::daily
