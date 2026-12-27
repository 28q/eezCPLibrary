#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedTrainCouplingYard.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedTrainCouplingYard.hpp.html
#include "detail/TransportTree.hpp"
#include "../tree/LinkCutPathFold.hpp"
#include <functional>

namespace eez::daily {
class OrderedTrainCouplingYard{
    std::vector<int> prev_,next_;LinkCutPathFold<int,std::plus<int>> forest_;
    static std::size_t count(int n){transport_detail::check(n>=0);return static_cast<std::size_t>(n);}
    void check_car(int v) const{transport_detail::check(v>=0 && static_cast<std::size_t>(v)<prev_.size());}
public:
    explicit OrderedTrainCouplingYard(int n):prev_(count(n),-1),next_(count(n),-1),forest_(std::vector<int>(count(n)),0,std::plus<int>{}){}
    bool couple(int tail,int head){check_car(tail);check_car(head);if(next_[tail]>=0 || prev_[head]>=0 || !forest_.link(tail,head))return false;next_[tail]=head;prev_[head]=tail;return true;}
    bool uncouple(int front,int back){check_car(front);check_car(back);if(next_[front]!=back || !forest_.cut(front,back))return false;next_[front]=prev_[back]=-1;return true;}
    std::vector<int> train(int v) const{check_car(v);while(prev_[v]>=0)v=prev_[v];std::vector<int> out;for(;v>=0;v=next_[v])out.push_back(v);return out;}
};
} // namespace eez::daily
