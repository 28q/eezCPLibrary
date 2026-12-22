#include "../fast/data-structure/SparseInversionEditIndex.hpp"
#include "../daily/data-structure/DynamicInversionCount.hpp"
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <span>
#include <stdexcept>
#include <string_view>
#include <vector>

using namespace eez::fast;

namespace {
using Index=SparseInversionEditIndex;
using Record=WeightedInversionRecord;
using Edit=SparseInversionEdit;
using I=std::int64_t;
using Wide=Index::Wide;
using Clock=std::chrono::steady_clock;
struct Report {double build,queries,total;std::vector<Wide> answers;};

const auto ms=[](auto d){return std::chrono::duration<double,std::milli>(d).count();};
double median(std::vector<double> x){std::sort(x.begin(),x.end());return x[x.size()/2];}

template<class Data>
Report indexed(const Data& data,const std::vector<std::vector<Edit>>& q) {
    const auto begin=Clock::now();
    const Index index(data);
    const auto built=Clock::now();
    std::vector<Wide> answer;
    for (const auto& edits:q) answer.push_back(index.score_after(edits));
    const auto done=Clock::now();
    return {ms(built-begin),ms(done-built),ms(done-begin),std::move(answer)};
}

Report registered_rollback(const std::vector<I>& data,const std::vector<std::vector<Edit>>& q) {
    const auto begin=Clock::now();
    std::vector<eez::daily::DynamicInversionCount<I>::Candidate> candidates;
    for (const auto& edits:q) for (const auto e:edits) candidates.emplace_back(e.index,e.replacement.value);
    eez::daily::DynamicInversionCount d(data,candidates);
    const auto built=Clock::now();
    std::vector<Wide> answer;
    for (const auto& edits:q) {
        for (const auto e:edits)
            if (!d.set(e.index,e.replacement.value)) throw std::runtime_error("registration error");
        answer.push_back(d.count());
        for (const auto e:edits)
            if (!d.set(e.index,data[e.index])) throw std::runtime_error("restore error");
    }
    const auto done=Clock::now();
    return {ms(built-begin),ms(done-built),ms(done-begin),std::move(answer)};
}

Wide rebuild_score(std::span<const Record> a) {
    std::vector<std::size_t> order(a.size()),rank(a.size());
    std::iota(order.begin(),order.end(),std::size_t{0});
    std::sort(order.begin(),order.end(),[&](std::size_t u,std::size_t v){return a[u].value<a[v].value;});
    std::size_t kinds=0;
    for (std::size_t i=0;i<order.size();++i) {
        if (!i||a[order[i]].value!=a[order[i-1]].value) ++kinds;
        rank[order[i]]=kinds-1;
    }
    eez::daily::FenwickTree<I> d(kinds);
    Wide count=0;
    for (auto i=a.size();i--;) {
        count+=Wide(a[i].weight)*d.prefix_sum(rank[i]);
        d.add(rank[i],a[i].weight);
    }
    return count;
}

Report rebuilt(const std::vector<Record>& data,const std::vector<std::vector<Edit>>& q) {
    const auto begin=Clock::now();
    std::vector<Record> changed=data;
    const auto built=Clock::now();
    std::vector<Wide> answer;
    for (const auto& edits:q) {
        for (const auto e:edits) changed[e.index]=e.replacement;
        answer.push_back(rebuild_score(changed));
        for (const auto e:edits) changed[e.index]=data[e.index];
    }
    const auto done=Clock::now();
    return {ms(built-begin),ms(done-built),ms(done-begin),std::move(answer)};
}

template<class F,class G>
void compare(std::string_view name,std::size_t n,std::size_t q,std::size_t k,F a,G b) {
    std::vector<double> fast,slow,fast_build,slow_build,fast_ask,slow_ask;
    for (int repetition=0;repetition<3;++repetition) {
        Report x,y;
        if (repetition%2) {x=a();y=b();}
        else {y=b();x=a();}
        if (x.answers!=y.answers) throw std::runtime_error("inversion edit benchmark disagrees");
        fast.push_back(x.total);slow.push_back(y.total);
        fast_build.push_back(x.build);slow_build.push_back(y.build);
        fast_ask.push_back(x.queries);slow_ask.push_back(y.queries);
    }
    std::cout<<name<<" N="<<n<<" Q="<<q<<" K="<<k<<std::fixed<<std::setprecision(2)
             <<" indexed="<<median(fast)<<"ms (build="<<median(fast_build)<<" ask="<<median(fast_ask)
             <<") baseline="<<median(slow)<<"ms (build="<<median(slow_build)<<" ask="<<median(slow_ask)
             <<")\n";
}

void unweighted() {
    constexpr std::size_t n=110000,q=12000,k=7;
    std::mt19937_64 rng(222318);
    std::vector<I> a(n);
    for (auto& x:a) x=static_cast<I>(rng()%1000000)-500000;
    std::vector<std::vector<Edit>> edits(q);
    for (auto& list:edits) for (std::size_t j=0;j<k;++j)
        list.push_back({rng()%n,{static_cast<I>(rng()%1000000)-500000,1}});
    compare("registered unweighted rollback",n,q,k,
        [&]{return indexed(a,edits);},[&]{return registered_rollback(a,edits);});
}

void weighted(std::string_view title,std::size_t n,std::size_t q,std::size_t k,bool dense) {
    std::mt19937_64 rng(222321);
    const auto record=[&] {
        return Record{static_cast<I>(rng()%1000000)-500000,static_cast<std::int32_t>(rng()%20001)-10000};
    };
    std::vector<Record> a(n);
    for (auto& x:a) x=record();
    std::vector<std::vector<Edit>> edits(q);
    for (auto& list:edits) for (std::size_t j=0;j<k;++j)
        list.push_back({dense?j:rng()%n,record()});
    compare(title,n,q,k,[&]{return indexed(a,edits);},[&]{return rebuilt(a,edits);});
}

} // namespace

int main() {
    unweighted();
    weighted("weighted sparse",20000,550,12,false);
    weighted("weighted dense",42000,6,42000,true);
}
