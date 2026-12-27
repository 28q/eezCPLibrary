#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicGroupCapacityRides.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicGroupCapacityRides.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct CyclicGroupCapacityRides {
    using U=std::uint64_t;struct Result{U boardings;int next;};
    static Result run(std::span<const std::uint32_t> a,U cap,U rides){
        using namespace transport_detail;int n=size(a.size());check(n>0);for(auto v:a)check(v>0&&v<=cap);
        std::vector<int> next(n);std::vector<U> load(n),seen(n),before(n);std::vector<bool> done(n);
        std::size_t r=0;U sum=0;for(std::size_t l=0;l<a.size();++l){while(r-l<a.size()&&a[r%a.size()]<=cap-sum){sum+=a[r%a.size()];++r;}
            load[l]=sum;next[l]=int(r%a.size());sum-=a[l];}
        int h=0;U count=0,total=0;while(count<rides&&!done[h]){done[h]=true;seen[h]=count;before[h]=total;total=add(total,load[h]);h=next[h];++count;}
        if(count<rides){U len=count-seen[h],gain=total-before[h],q=(rides-count)/len;
            if(q&&gain>(std::numeric_limits<U>::max()-total)/q)throw std::overflow_error("cumulative boardings");
            total+=q*gain;count+=q*len;while(count<rides){total=add(total,load[h]);h=next[h];++count;}}
        return {total,h};
    }
};
} // namespace eez::daily
