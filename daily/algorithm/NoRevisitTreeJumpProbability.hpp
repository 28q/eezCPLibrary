#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoRevisitTreeJumpProbability.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NoRevisitTreeJumpProbability.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct TreeJumpProbability{
    bool positive;std::vector<int> denominator_factors;
    long double approximate()const{if(!positive)return 0;long double p=1;for(int f:denominator_factors)p/=f;return p;}
};
inline TreeJumpProbability no_revisit_tree_jump_probability(const std::vector<int>& p,int target,std::uint64_t time){
    using namespace transport_detail;Tree t(p);check(target>=0 && target<t.n);U depth=U(t.depth[target]);
    if(time<depth || (time>depth && !t.child[target].empty()))return {false,{}};
    TreeJumpProbability ans{true,{}};
    for(int v=target;v!=t.root;v=p[v]){int k=size(t.child[p[v]].size());if(k>1)ans.denominator_factors.push_back(k);}
    return ans;
}
} // namespace eez::daily
