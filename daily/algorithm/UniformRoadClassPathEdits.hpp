#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformRoadClassPathEdits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformRoadClassPathEdits.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <bit>
#include <utility>

namespace eez::daily {
class UniformRoadClassPathEdits{
    transport_detail::Tree tree_;std::vector<std::array<int,26>> prefix_;std::vector<std::vector<int>> up_;
public:
    UniformRoadClassPathEdits(const std::vector<int>& p,const std::vector<int>& label):tree_(p),prefix_(p.size()){
        using namespace transport_detail;check(label.size()==p.size() && label[tree_.root]==0);int n=tree_.n,L=int(std::bit_width(unsigned(n)));
        up_.assign(L,std::vector<int>(n));
        for(int v:tree_.order){up_[0][v]=v==tree_.root?v:p[v];if(v!=tree_.root){check(label[v]>=1 && label[v]<=26);prefix_[v]=prefix_[p[v]];++prefix_[v][label[v]-1];}}
        for(int j=1;j<L;++j)for(int i=0;i<n;++i)up_[j][i]=up_[j-1][up_[j-1][i]];
    }
    std::pair<int,int> query(int a,int b)const{
        int n=tree_.n;transport_detail::check(a>=0 && a<n && b>=0 && b<n);if(a==b)return {0,0};
        int x=a,y=b;if(tree_.depth[x]<tree_.depth[y])std::swap(x,y);int z=tree_.depth[x]-tree_.depth[y];
        for(int i=0;z;++i,z/=2)if(z%2)x=up_[i][x];
        if(x!=y){for(int j=int(up_.size())-1;j>=0;--j)if(up_[j][x]!=up_[j][y]){x=up_[j][x];y=up_[j][y];}x=up_[0][x];}
        int total=0,most=0,color=0;
        for(int i=0;i<26;++i){int c=(prefix_[a][i]-prefix_[x][i])+(prefix_[b][i]-prefix_[x][i]);total+=c;if(c>most){most=c;color=i+1;}}
        return {total-most,color};
    }
};
} // namespace eez::daily
