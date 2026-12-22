#include "../fast/string/DynamicRegularSubstringIndex.hpp"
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

using Answer=DynamicRegularSubstringAnswer;
using Clock=std::chrono::steady_clock;
struct Operation { bool edit; std::size_t l,r; int symbol; };

class FreshStateScan {
    struct Group { std::uint64_t count=0; std::size_t first=0,last=0; };
    std::vector<int> text_;
    std::span<const int> delta_;
    std::vector<unsigned char> accepted_;
    int states_,initial_;
    std::vector<Group> a_,b_;

    static void put(Group& g,Group x) {
        if (!g.count) g=x;
        else {
            g.count+=x.count;
            g.first=std::min(g.first,x.first);
            g.last=std::max(g.last,x.last);
        }
    }
    static void take(std::optional<Answer::Interval>& best,std::size_t l,std::size_t r,bool longest) {
        if (!best) {best.emplace(l,r);return;}
        const auto old=best->second-best->first,h=r-l;
        if (h==old?l<best->first:(longest?h>old:h<old)) best.emplace(l,r);
    }

public:
    FreshStateScan(const std::vector<int>& text,int states,int initial,
                   const std::vector<int>& delta,const std::vector<int>& accepted)
        :text_(text),delta_(delta),accepted_(states),states_(states),initial_(initial),
         a_(states),b_(states) {
        for (int q:accepted) accepted_[q]=1;
    }
    void set(std::size_t i,int c){text_[i]=c;}
    Answer query(std::size_t l,std::size_t r) {
        Answer answer;
        std::fill(a_.begin(),a_.end(),Group{});
        for (;l<r;++l) {
            put(a_[initial_],{1,l,l});
            std::fill(b_.begin(),b_.end(),Group{});
            const int* row=delta_.data()+text_[l]*states_;
            for (int q=0;q<states_;++q) if (row[q]>=0&&a_[q].count) put(b_[row[q]],a_[q]);
            for (int q=0;q<states_;++q) if (accepted_[q]&&b_[q].count) {
                answer.count+=b_[q].count;
                take(answer.shortest,b_[q].last,l+1,false);
                take(answer.longest,b_[q].first,l+1,true);
            }
            a_.swap(b_);
        }
        return answer;
    }
};

template<class Index>
std::vector<Answer> apply(Index& idx,const std::vector<Operation>& ops) {
    std::vector<Answer> answer;
    answer.reserve(ops.size());
    for (const auto [edit,l,r,symbol]:ops) {
        if (edit) idx.set(l,symbol);
        else answer.push_back(idx.query(l,r));
    }
    return answer;
}

struct Timed { double build,operations,total; std::vector<Answer> answer; };

template<class Create>
Timed timed(const Create& make,const std::vector<Operation>& ops) {
    const auto start=Clock::now();
    auto engine=make();
    const auto built=Clock::now();
    auto answer=apply(engine,ops);
    const auto end=Clock::now();
    const auto ms=[](auto elapsed){return std::chrono::duration<double,std::milli>(elapsed).count();};
    return {ms(built-start),ms(end-built),ms(end-start),std::move(answer)};
}
double median(std::vector<double> a) {std::sort(a.begin(),a.end());return a[a.size()/2];}

void run(std::string_view name,std::size_t n,std::size_t operations,int states,bool short_windows) {
    constexpr int sigma=5;
    std::mt19937_64 rng(221919);
    std::vector<int> text(n),delta(sigma*states),accepted;
    for (auto& c:text) c=static_cast<int>(rng()%sigma);
    for (auto& v:delta) v=static_cast<int>(rng()%(states+1))-1;
    for (int q=0;q<states;++q) if (q%3==0) accepted.push_back(q);
    std::vector<Operation> ops;
    for (std::size_t i=0;i<operations;++i) {
        if (i%4==0) ops.push_back({true,rng()%n,0,static_cast<int>(rng()%sigma)});
        else {
            auto l=rng()%(n+1),r=rng()%(n+1);
            if (short_windows) r=std::min(n,l+r%8);
            if (l>r) std::swap(l,r);
            ops.push_back({false,l,r,0});
        }
    }
    const auto index=[&]{return DynamicRegularSubstringIndex(text,states,sigma,0,delta,accepted);};
    const auto scan=[&]{return FreshStateScan(text,states,0,delta,accepted);};
    std::vector<double> construct,index_ops,index_total,scan_total;
    for (int rep=0;rep<3;++rep) {
        Timed a,b;
        if (rep%2) {a=timed(index,ops);b=timed(scan,ops);}
        else {b=timed(scan,ops);a=timed(index,ops);}
        if (a.answer!=b.answer) throw std::runtime_error("DFA profile timing disagrees");
        construct.push_back(a.build);index_ops.push_back(a.operations);
        index_total.push_back(a.total);scan_total.push_back(b.total);
    }
    std::cout<<name<<" n="<<n<<" ops="<<operations<<" K="<<states<<std::fixed<<std::setprecision(2)
             <<" index="<<median(index_total)<<"ms (build="<<median(construct)
             <<"ms ops="<<median(index_ops)<<"ms) full-state scan="<<median(scan_total)<<"ms\n";
}
} // namespace

int main() {
    run("mixed broad",90000,4200,8,false);
    run("many states broad",50000,2100,36,false);
    run("tiny ranges",90000,14000,3,true);
    run("few tiny with many states",90000,80,36,true);
}
