#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoPassingDownhillArrival.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NoPassingDownhillArrival.hpp.html
#include "detail/TransportTree.hpp"
#include <cmath>

namespace eez::daily {
class NoPassingDownhillArrival {
public:
    struct Observation{long double time,position;};
private:
    long double end_;std::vector<Observation> points_;
public:
    NoPassingDownhillArrival(long double distance,const std::vector<Observation>& observations):end_(distance) {
        using transport_detail::check;check(std::isfinite(distance)&&distance>0&&!observations.empty()&&observations.front().time==0);
        for(std::size_t i=0;i<observations.size();++i){auto [t,x]=observations[i];check(std::isfinite(t)&&std::isfinite(x)&&x>=0);
            if(i)check(observations[i-1].time<t&&observations[i-1].position<=x);}
        check(observations.back().position>=distance);
        for(auto z:observations){if(z.position<distance){points_.push_back(z);continue;}
            if(points_.empty())points_.push_back({0,distance});else{auto p=points_.back();long double f=(distance-p.position)/(z.position-p.position);points_.push_back({p.time+f*(z.time-p.time),distance});}break;}
    }
    long double earliest(long double acceleration) const {
        using transport_detail::check;check(std::isfinite(acceleration)&&acceleration>0);
        long double scale=std::sqrt(2.L)/std::sqrt(acceleration),anim=std::sqrt(end_)*scale,delay=0;
        for(auto [t,x]:points_)delay=std::max(delay,t-std::sqrt(x)*scale);
        long double out=delay+anim;if(!std::isfinite(out))throw std::overflow_error("travel time");return out;
    }
};
} // namespace eez::daily
