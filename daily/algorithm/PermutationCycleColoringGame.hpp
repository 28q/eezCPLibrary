// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationCycleColoringGame.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationCycleColoringGame.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include <algorithm>
#include <vector>
namespace eez::daily::arrangement {
// Two players alternately color 1..k uncolored vertices all red or all blue.
// First player wins exactly if each permutation cycle is monochromatic at the end.
inline bool permutation_cycle_coloring_game_first_wins(const std::vector<int>& p,int k){
    detail::permutation(p);int n=detail::size(p.size());
    if(k<1||k>20)throw std::invalid_argument("1<=K<=20 required");
    if(!n)return true;
    std::vector<unsigned char> used(n);std::vector<int> dp(k+1,-1);dp[0]=0;
    int defect=0,cost_large=0,singletons=0,nontrivial_cost=0,big_count=0,max_size=0;bool any_affordable=false;
    for(int i=0;i<n;++i)if(!used[i]){
        int s=0;for(int j=i;!used[j];j=p[j]){used[j]=1;++s;}
        defect+=s-1;if(s>=3)cost_large+=s;
        if(s==1)++singletons;else nontrivial_cost+=s;
        if(s>k)++big_count;
        max_size=std::max(max_size,s);
        if(s<=k){any_affordable=true;for(int c=k;c>=s;--c)if(dp[c-s]>=0)dp[c]=std::max(dp[c],dp[c-s]+s-1);}
    }
    if(!any_affordable)return false;
    if(big_count){
        if(max_size>k+1)return false;
        if(k==1)return singletons%2==1;
        if(big_count!=1)return false;
        int mandatory=nontrivial_cost-(k+1);
        for(int singles=0;singles<=singletons&&mandatory+singles<=k;++singles){
            if(mandatory+singles>0&&(singletons-singles)%(k+1)==0)return true;
        }
        return false;
    }
    if(cost_large<=k)return true; // all remaining cycles have length <=2
    for(int c=1;c<=k;++c)if(dp[c]>=0&&defect-dp[c]<=k)return true;
    return false;
}
} // namespace eez::daily::arrangement
