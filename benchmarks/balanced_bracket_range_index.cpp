#include "../fast/string/BalancedBracketRangeIndex.hpp"
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

using namespace eez::fast;

namespace {
using Clock=std::chrono::steady_clock;
using Range=std::pair<std::size_t,std::size_t>;

class StackScan {
    struct Open { std::size_t i,start; std::uint64_t endings; int type; };
    const std::vector<int>& symbols_;
    std::vector<Open> stack_;
public:
    explicit StackScan(const std::vector<int>& symbols):symbols_(symbols) {}
    BalancedBracketRangeAnswer query(std::size_t l,std::size_t r) {
        stack_.clear();
        std::uint64_t endings=0;
        std::size_t first=l;
        BalancedBracketRangeAnswer answer;
        for (auto i=l;i<r;++i) {
            const int c=symbols_[i];
            if (c>0) {
                stack_.push_back({i,first,endings,c});
                endings=0;
            } else if (c<0&&!stack_.empty()&&std::int64_t(c)+stack_.back().type==0) {
                const auto entry=stack_.back();stack_.pop_back();
                first=entry.endings?entry.start:entry.i;
                endings=entry.endings+1;
                answer.count+=endings;
                if (!answer.longest||i+1-first>answer.longest->second-answer.longest->first||
                    (i+1-first==answer.longest->second-answer.longest->first&&first<answer.longest->first))
                    answer.longest.emplace(first,i+1);
            } else {
                stack_.clear();
                endings=0;
            }
        }
        return answer;
    }
};

template<class Create>
auto timed(const Create& create,const std::vector<Range>& q) {
    const auto start=Clock::now();
    auto index=create();
    const auto built=Clock::now();
    std::vector<BalancedBracketRangeAnswer> answer;
    answer.reserve(q.size());
    for (const auto& [l,r]:q) answer.push_back(index.query(l,r));
    const auto end=Clock::now();
    const auto ms=[](auto elapsed){return std::chrono::duration<double,std::milli>(elapsed).count();};
    return std::pair{std::vector{ms(built-start),ms(end-built),ms(end-start)},std::move(answer)};
}

double median(std::vector<double> a) {std::sort(a.begin(),a.end());return a[a.size()/2];}

void run(std::string_view name,std::size_t n,std::size_t q,bool deep,bool narrow) {
    std::mt19937_64 rng(222020);
    std::vector<int> a;
    if (deep) {
        a.assign(n,1);
        std::fill(a.begin()+n/2,a.end(),-1);
    } else {
        while (a.size()<n) {
            for (int i=0;i<15;++i) a.push_back(i%4+1);
            for (int i=0;i<28;++i) {
                const int x=1+static_cast<int>(rng()%4);
                a.push_back(x);a.push_back(-x);
            }
            for (int i=15;i--;) a.push_back(-(i%4+1));
            if (rng()%12==0) { a.push_back(0);a.push_back(-2); }
        }
        a.resize(n);
    }
    std::vector<Range> queries;
    for (std::size_t i=0;i<q;++i) {
        auto l=rng()%(n+1),r=rng()%(n+1);
        if (narrow) r=std::min(n,l+r%9);
        if (l>r) std::swap(l,r);
        queries.emplace_back(l,r);
    }
    const auto index=[&]{return BalancedBracketRangeIndex(a);};
    const auto scan=[&]{return StackScan(a);};
    std::vector<double> build,ask,total,linear;
    for (int repetition=0;repetition<3;++repetition) {
        std::pair<std::vector<double>,std::vector<BalancedBracketRangeAnswer>> fast,ref;
        if (repetition%2) {fast=timed(index,queries);ref=timed(scan,queries);}
        else {ref=timed(scan,queries);fast=timed(index,queries);}
        if (fast.second!=ref.second) throw std::runtime_error("bracket stack mismatch");
        build.push_back(fast.first[0]);ask.push_back(fast.first[1]);total.push_back(fast.first[2]);
        linear.push_back(ref.first[2]);
    }
    std::cout<<name<<" n="<<n<<" q="<<q<<std::fixed<<std::setprecision(2)
             <<" index="<<median(total)<<"ms (build="<<median(build)<<"ms queries="<<median(ask)
             <<"ms) stack="<<median(linear)<<"ms\n";
}

} // namespace

int main() {
    run("mixed typed broad",140000,12000,false,false);
    run("deep broad",160000,10000,true,false);
    run("short windows",140000,12000,false,true);
    run("few broad",140000,8,false,false);
}
