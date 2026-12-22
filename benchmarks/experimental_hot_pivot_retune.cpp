#include "../fast/data-structure/HotPivotWaveletMatrix.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <optional>
#include <random>
#include <stdexcept>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace {
using U=std::uint64_t;
using Plain=eez::DynamicWaveletMatrix<U,64>;
using Hot=eez::HotPivotWaveletMatrix<U,64>;
using Clock=std::chrono::steady_clock;
constexpr U old_pivot=1ULL<<62;
constexpr U new_pivot=UINT64_MAX-7;
constexpr int modes=5;
enum Mode {plain,frozen,retune,known_export,known_mirror};
struct Query{int op,l,r,k;U x;};
struct Run {
    double thread,total,retune;
    bool changed;
    std::vector<std::array<U,3>> output;
};
double thread_ms(){
#if defined(CLOCK_THREAD_CPUTIME_ID)
    timespec t{};
    if(clock_gettime(CLOCK_THREAD_CPUTIME_ID,&t)==0)
        return 1000.0*double(t.tv_sec)+0.000001*double(t.tv_nsec);
#endif
    return 0;
}
template<class Duration>double ms(Duration d){
    return std::chrono::duration<double,std::milli>(d).count();
}
std::optional<U> expected(std::vector<U> values){
    std::sort(values.begin(),values.end());
    std::optional<U> out;
    std::size_t best=values.size()/4;
    for(std::size_t i=0;i<values.size();){
        std::size_t j=i+1;
        while(j<values.size()&&values[j]==values[i])++j;
        if(j-i>best){best=j-i;out=values[i];}
        i=j;
    }
    return out;
}
std::vector<U> export_values(Hot& a){
    a.prepare_quad_queries();
    std::vector<U> values(static_cast<std::size_t>(a.size()));
    std::array<int,256> positions;
    for(int p=0;p<a.size();){
        const int len=std::min(int(positions.size()),a.size()-p);
        for(int j=0;j<len;++j)positions[j]=p+j;
        a.access_many(positions.data(),len,values.data()+p);
        p+=len;
    }
    return values;
}
void rebuild_known(Hot& a,const std::vector<U>& values,std::optional<U> want){
    if(want)a.build(values,*want);
    else a.build(values); // An exact empty oracle means no pivot can qualify.
}
template<class Matrix>
Run simulate(const std::vector<U>& initial,const std::vector<U>& phase,
             const std::vector<Query>& queries,int mode,std::optional<U> want){
    const auto cpu=thread_ms();
    const auto begin=Clock::now();
    Matrix a(initial);
    std::vector<std::array<U,3>> out;
    out.reserve(phase.size()+queries.size());
    for(int i=0;i<int(phase.size());++i)out.push_back({a.set(i,phase[i]),0,0});
    double re=0;
    bool changed=false;
    if constexpr(std::is_same_v<Matrix,Hot>){
        if(mode>=retune){
            const auto previous=a.pivot();
            const auto t=Clock::now();
            if(mode==retune)changed=a.retune_pivot();
            else if(previous!=want){
                if(mode==known_export)rebuild_known(a,export_values(a),want);
                else rebuild_known(a,phase.empty()?initial:phase,want);
                changed=true;
            }
            re=ms(Clock::now()-t);
            if(a.pivot()!=want||changed!=(previous!=want))throw std::logic_error("wrong retune selection");
        }
    }else{(void)mode;(void)want;}
    for(auto [op,l,r,k,x]:queries){
        if(op==0)out.push_back({a.set(l,x),0,0});
        else if(op==1){
            const auto q=a.kth_smallest_with_count(l,r,k);
            out.push_back({q.value,U(q.less),U(q.equal)});
        }else if(op==2){
            const auto q=a.rank_all(l,r,x);
            out.push_back({U(q.less),U(q.equal),U(q.greater)});
        }else if(op==3){
            const auto q=a.neighbors(l,r,x);
            out.push_back({q.previous.value_or(0),q.next.value_or(0),U(bool(q.previous))+2*U(bool(q.next))});
        }else out.push_back({a.access(l),0,0});
    }
    return {thread_ms()-cpu,ms(Clock::now()-begin),re,changed,std::move(out)};
}
double median(std::vector<double> a){
    std::sort(a.begin(),a.end());
    return a[a.size()/2];
}
void probe(const char* label,int n,int q,int shape){
    if(const char* cases=std::getenv("EEZ_WM_CASES");cases&&std::string_view(cases).find(label)==std::string_view::npos)return;
    std::mt19937_64 rng(7109425+unsigned(shape));
    const auto biased=[&](U hot){return rng()%20?hot:rng();};
    std::vector<U> initial(n),phase;
    for(int i=0;i<n;++i)
        initial[i]=shape==3||shape==6?U(i):shape==5?(i%5<2?old_pivot:U(i)):biased(old_pivot);
    const bool transition=1<=shape&&shape<=4;
    if(transition){
        phase.resize(n);
        for(int i=0;i<n;++i)phase[i]=shape==2?U(i)+1000:shape==4?new_pivot:biased(new_pivot);
    }
    const auto want=expected(transition?phase:initial);
    std::vector<Query> queries;
    queries.reserve(q);
    for(int i=0;i<q;++i){
        const int bucket=int(rng()%100);
        const int op=bucket<48?0:1+bucket%4;
        int l=int(rng()%unsigned(n)),r=int(rng()%unsigned(n+1)),k=0;
        if(op&&r<=l){if(r<l)std::swap(l,r);else ++r;}
        if(op)k=int(rng()%unsigned(r-l));
        const U x=shape==2||shape==6?rng():biased(transition?new_pivot:old_pivot);
        queries.push_back({op,l,r,k,x});
    }
    const auto run=[&](int which){
        if(which==plain)return simulate<Plain>(initial,phase,queries,which,want);
        return simulate<Hot>(initial,phase,queries,which,want);
    };
    if(const char* single=std::getenv("EEZ_WM_SINGLE")){
        if(single[0]<'0'||single[0]>='0'+modes||single[1])throw std::logic_error("unknown single mode");
        const int mode=single[0]-'0';
        const auto res=run(mode);
        U checksum=0;
        for(const auto& row:res.output)checksum+=row[0]+U(251)*row[1]+U(65539)*row[2];
        std::cout<<label<<" mode="<<mode<<" records="<<res.output.size()<<" checksum="<<checksum<<std::endl;
        return;
    }
    std::vector<int> enabled{plain,frozen,retune,known_export,known_mirror};
    if(const char* only=std::getenv("EEZ_WM_MODES")){
        const std::string_view vars=only;
        enabled.erase(std::remove_if(enabled.begin()+1,enabled.end(),[&](int j){return vars.find(char('0'+j))==vars.npos;}),enabled.end());
    }
    const int rounds=std::getenv("EEZ_WM_QUICK")?3:5;
    std::array<std::vector<double>,modes> thread,wall,retune_time;
    for(int t=0;t<rounds;++t){
        std::array<Run,modes> res;
        for(std::size_t j=0;j<enabled.size();++j){const int i=enabled[(std::size_t(t)+j)%enabled.size()];res[i]=run(i);}
        for(int j:enabled){
            if(res[j].output!=res[0].output)throw std::logic_error("wrong phase answers");
            thread[j].push_back(res[j].thread);wall[j].push_back(res[j].total);retune_time[j].push_back(res[j].retune);
            if(std::getenv("EEZ_WM_RAW"))std::cout<<label<<" rep="<<t<<" mode="<<j<<" thread="<<res[j].thread
                                                <<" wall="<<res[j].total<<" retune="<<res[j].retune
                                                <<" changed="<<res[j].changed<<std::endl;
        }
    }
    std::cout<<std::fixed<<std::setprecision(3)<<label<<" N="<<n<<" before="<<phase.size()<<" after="<<q;
    for(int j:enabled)std::cout<<" r"<<j<<"="<<median(thread[j])<<" ms (wall "<<median(wall[j])
                              <<", rebuild "<<median(retune_time[j])<<")";
    std::cout<<std::endl;
}
}
int main(){
    probe("change-and-continue",100000,170000,1);
    probe("change-then-short",100000,120,1);
    probe("change-all-identical",100000,70000,4);
    probe("diffuse-and-continue",75000,135000,2);
    probe("initially-diffuse",85000,125000,3);
    probe("same-then-short",100000,120,0);
    probe("same-minority-then-short",100000,120,5);
    probe("same-no-pivot-then-short",100000,120,6);
    probe("same-and-continue",100000,170000,0);
}
