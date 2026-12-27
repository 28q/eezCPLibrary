#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToggleCompleteStationPath.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ToggleCompleteStationPath.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
class ToggleCompleteStationPath{
    std::vector<int> p_,on_,children_;int vertices_=0,edges_=0,two_=0,many_=0,two_id_=0;
    void classify(int v,int delta){if(v<0 || !on_[v])return;if(children_[v]==2){two_+=delta;two_id_^=v;}else if(children_[v]>2)many_+=delta;}
public:
    ToggleCompleteStationPath(std::vector<int> p,std::vector<int> active):p_(std::move(p)),on_(std::move(active)){
        using namespace transport_detail;Tree t(p_);check(on_.size()==p_.size());bits(on_);children_.assign(t.n,0);
        for(int v=0;v<t.n;++v)if(on_[v]){++vertices_;if(p_[v]>=0)++children_[p_[v]];}
        for(int v=0;v<t.n;++v){if(on_[v])edges_+=children_[v];classify(v,1);}
    }
    bool is_path() const{return vertices_>0 && edges_==vertices_-1 && !many_ && (two_==0 || (two_==1 && (p_[two_id_]<0 || !on_[p_[two_id_]])));}
    bool toggle(int v){transport_detail::check(v>=0 && static_cast<std::size_t>(v)<p_.size());int par=p_[v],delta=on_[v]?-1:1;classify(v,-1);classify(par,-1);
        vertices_+=delta;edges_+=delta*(children_[v]+(par>=0 && on_[par]));on_[v]^=1;if(par>=0)children_[par]+=delta;
        classify(v,1);classify(par,1);return is_path();}
};
} // namespace eez::daily
