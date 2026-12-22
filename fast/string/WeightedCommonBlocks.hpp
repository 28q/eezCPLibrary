// https://28q.github.io/eezCPLibrary/fast/string/WeightedCommonBlocks.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/fast/string/WeightedCommonBlocks.hpp
#pragma once
#include <algorithm>
#include <cstdint>
#include <deque>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::fast {

// Select ordered, nonoverlapping equal substrings (length k..u) in two sequences.
// Score = sum of selected site weights on BOTH axes + a signed bonus per block.
struct WeightedCommonBlocks {
    using I64=std::int64_t;
    using Wide=__int128_t;
    using Seq=std::span<const I64>;
    enum class Method { automatic, sparse, dense, trivial };
    struct Options {
        Method method=Method::automatic;
        bool restore=true;
        std::uint64_t max_sparse_matches=3'000'000, max_dense_cells=32'000'000;
    };
    struct Block { int row, col, length; };
    struct Result { Wide score=0; std::vector<Block> blocks; Method method=Method::trivial; };

private:
    static bool possible(std::size_t n,std::size_t m,int k,int u,Options opt) {
        if(k<1 || u<k || (opt.method!=Method::automatic && opt.method!=Method::sparse && opt.method!=Method::dense))
            throw std::invalid_argument("invalid common-block bounds or method");
        constexpr auto limit=std::size_t(std::numeric_limits<int>::max());
        if(n>=limit || m>=limit || n+m>=limit) throw std::length_error("common-block sequences too long");
        return std::size_t(k)<=std::min(n,m);
    }
    static std::vector<I64> byte_symbols(std::string_view s) {
        std::vector<I64> out; out.reserve(s.size());
        for(unsigned char c:s) out.push_back(c);
        return out;
    }
    // Exact K-window classes, no hashes. Pair two equal-length ranked prefixes;
    // the last doubling may overlap to cover exactly k positions.
    static std::vector<int> window_ids(Seq a,Seq b,int k) {
        int n=int(a.size()), z=n+int(b.size());
        std::vector<int> perm(z), rank(z), tmp(z), nr(z), count(std::size_t(z)+1);
        std::iota(perm.begin(),perm.end(),0);
        auto symbol=[&](int i){return i<n?a[i]:b[i-n];};
        std::sort(perm.begin(),perm.end(),[&](int i,int j){return symbol(i)<symbol(j);});
        int classes=0;
        for(int i=0;i<z;++i) {
            if(!i || symbol(perm[i])!=symbol(perm[i-1])) ++classes;
            rank[perm[i]]=classes;
        }
        for(int len=1;len<k && classes<z;) {
            int shift=std::min(len,k-len);
            auto second=[&](int i){return i<z-shift ? rank[i+shift]:0;};
            auto sort_key=[&](const std::vector<int>& in,std::vector<int>& out,auto key){
                std::fill_n(count.begin(),std::size_t(classes)+1,0);
                for(int i:in) ++count[key(i)];
                int sum=0;
                for(int c=0;c<=classes;++c){int v=count[c];count[c]=sum;sum+=v;}
                for(int i:in) out[count[key(i)]++]=i;
            };
            sort_key(perm,tmp,second);
            sort_key(tmp,perm,[&](int i){return rank[i];});
            classes=0;
            for(int j=0;j<z;++j){
                int i=perm[j];
                if(!j || rank[i]!=rank[perm[j-1]] || second(i)!=second(perm[j-1])) ++classes;
                nr[i]=classes;
            }
            rank.swap(nr); len+=shift;
        }
        return rank;
    }
    template<class T> static std::vector<T> prefix(Seq a) {
        std::vector<T> p(a.size()+1);
        for(std::size_t i=0;i<a.size();++i) p[i+1]=p[i]+a[i];
        return p;
    }
    template<class T> static Result dense(Seq a,Seq b,Seq wa,Seq wb,int k,int u,I64 bonus,bool restore) {
        int n=int(a.size()),m=int(b.size()), pitch=m+1;
        auto pa=prefix<T>(wa),pb=prefix<T>(wb);
        // K-back DP rows are needed at proposed block starts. Store signed moves
        // separately only for traceback (>0=take length, 0=up, -1=left).
        std::vector<T> history(std::size_t(k+1)*pitch);
        std::vector<int> move(restore?(std::size_t(n)+1)*pitch:0);
        std::vector<std::deque<std::pair<T,int>>> diagonals(pitch);
        std::vector<int> run(pitch);
        for(int i=1;i<=n;++i){
            int row=i%(k+1);
            auto cur=history.data()+std::size_t(row)*pitch;
            auto prev=history.data()+std::size_t(row?row-1:k)*pitch;
            auto base=history.data()+std::size_t(row==k?0:row+1)*pitch;
            int d=pitch-i%pitch, previous_run=0;
            int* moves=restore?move.data()+std::size_t(i)*pitch:nullptr;
            for(int j=1;j<=m;++j){
                if(++d>=pitch) d-=pitch;
                T v=prev[j]; int step=0;
                if(cur[j-1]>v){v=cur[j-1];step=-1;}
                int before=run[j];
                run[j]=a[i-1]==b[j-1]?previous_run+1:0;
                previous_run=before;
                if(run[j]>=k){
                    auto& q=diagonals[d];
                    if(run[j]==k)q.clear();
                    while(!q.empty() && q.front().second<i-u) q.pop_front();
                    T candidate=base[j-k]-pa[i-k]-pb[j-k]+T(bonus);
                    while(!q.empty() && q.back().first<=candidate) q.pop_back();
                    q.emplace_back(candidate,i-k);
                    T take=q.front().first+pa[i]+pb[j];
                    if(take>v){v=take; step=i-q.front().second;}
                }
                cur[j]=v;
                if(moves)moves[j]=step;
            }
        }
        Result out{history[std::size_t(n%(k+1))*pitch+m],{},Method::dense};
        if(restore){
            for(int i=n,j=m;i && j;){
                int step=move[std::size_t(i)*pitch+j];
                if(step==0) --i;
                else if(step<0) --j;
                else {i-=step;j-=step;out.blocks.push_back({i,j,step});}
            }
            std::reverse(out.blocks.begin(),out.blocks.end());
        }
        return out;
    }
    template<class T> static Result sparse(Seq wa,Seq wb,int k,int u,I64 bonus,bool restore,
             const std::vector<int>& id,const std::vector<int>& offset,const std::vector<int>& positions,
             std::size_t h) {
        int n=int(wa.size()),m=int(wb.size());
        auto pa=prefix<T>(wa),pb=prefix<T>(wb);
        struct Node {T key,value; int row,col,back,next;};
        struct Link {int start,parent;};
        struct Diag {int last=-2,front=-1,back=-1;};
        std::vector<Node> nodes; nodes.reserve(h);
        std::vector<Link> links; if(restore)links.reserve(h);
        std::vector<Diag> diag(n+m);
        std::vector<int> bit(std::size_t(m)+1,-1),rows(n-k+2);
        auto better=[&](int p,int q){
            if(p<0) return q;
            if(q<0) return p;
            return nodes[p].value>=nodes[q].value?p:q;
        };
        auto query=[&](int j){int ret=-1;for(;j;j&=j-1)ret=better(ret,bit[j]);return ret;};
        auto add=[&](int i){
            if(nodes[i].value<=0) return;
            for(std::size_t j=std::size_t(nodes[i].col+k);j<bit.size();j+=j&-j)
                bit[j]=better(bit[j],i);
        };
        int end=-1;
        for(int i=0;i<=n-k;++i){
            if(i>=k) for(int z=rows[i-k];z<rows[i-k+1];++z) add(z);
            for(int pos=offset[id[i]];pos<offset[id[i]+1];++pos){
                int j=positions[pos],p=query(j),here=int(nodes.size());
                T key=(p<0?T(0):nodes[p].value)-pa[i]-pb[j]+T(bonus);
                auto& d=diag[n-i-1+j];
                if(d.last!=i-1) d.front=d.back=-1;
                d.last=i;
                while(d.back>=0 && nodes[d.back].key<=key) d.back=nodes[d.back].back;
                if(d.back<0) d.front=here; else nodes[d.back].next=here;
                nodes.push_back({key,0,i,j,d.back,-1});d.back=here;
                while(nodes[d.front].row<i-(u-k)){
                    d.front=nodes[d.front].next;nodes[d.front].back=-1;
                }
                nodes[here].value=nodes[d.front].key+pa[i+k]+pb[j+k];
                if(restore)links.push_back({d.front,p});
                if(nodes[here].value>0)end=better(end,here);
            }
            rows[i+1]=int(nodes.size());
        }
        Result out{end<0?0:Wide(nodes[end].value),{},Method::sparse};
        if(restore) {
            while(end>=0){
                int source=links[end].start;
                const auto& s=nodes[source];
                out.blocks.push_back({s.row,s.col,nodes[end].row-s.row+k});
                end=links[source].parent;
            }
            std::reverse(out.blocks.begin(),out.blocks.end());
        }
        return out;
    }

public:
    static Result solve(Seq a,Seq b,Seq wa,Seq wb,int k,int u,I64 bonus,Options opt) {
        if(wa.size()!=a.size() || wb.size()!=b.size()) throw std::invalid_argument("weight lengths do not match");
        if(!possible(a.size(),b.size(),k,u,opt))return {};
        constexpr auto imax=std::size_t(std::numeric_limits<int>::max());
        bool flip=a.size()<b.size();
        if(flip){std::swap(a,b);std::swap(wa,wb);}
        int n=int(a.size()),m=int(b.size());
        u=std::min(u,m);
        auto ab=[](I64 x)->Wide{return x<0?-Wide(x):Wide(x);};
        Wide bound=ab(bonus)*(m/k);
        for(I64 x:wa)bound+=ab(x);
        for(I64 x:wb)bound+=ab(x);
        bool narrow=bound<=Wide(std::numeric_limits<I64>::max())/4;
        const std::uint64_t grid=std::uint64_t(n)*m;
        bool allow_dense=grid<=opt.max_dense_cells;
        std::vector<int> id,off,positions;
        std::uint64_t h=0;
        bool use_dense=opt.method==Method::dense || (opt.method==Method::automatic && grid<=2048 && allow_dense);
        if(!use_dense){
            id=window_ids(a,b,k);
            off.assign(std::size_t(*std::max_element(id.begin(),id.end()))+2,0);
            for(int j=0;j<=m-k;++j)++off[id[n+j]+1];
            std::partial_sum(off.begin(),off.end(),off.begin());
            for(int i=0;i<=n-k;++i)h+=std::uint64_t(off[id[i]+1]-off[id[i]]);
            if(!h)return {};
            bool ok=h<=opt.max_sparse_matches && h<imax;
            use_dense=opt.method==Method::automatic && allow_dense && (!ok || h>grid/12);
            if(!use_dense){
                if(!ok)throw std::length_error("too many equal windows for sparse common blocks");
                auto next=off; positions.resize(m-k+1);
                for(int j=0;j<=m-k;++j)positions[next[id[n+j]]++]=j;
            }
        }
        Result out;
        if(use_dense){
            if(!allow_dense) throw std::length_error("dense common-block grid exceeds limit");
            out=narrow?dense<I64>(a,b,wa,wb,k,u,bonus,opt.restore):dense<Wide>(a,b,wa,wb,k,u,bonus,opt.restore);
        } else {
            out=narrow?sparse<I64>(wa,wb,k,u,bonus,opt.restore,id,off,positions,h):
                       sparse<Wide>(wa,wb,k,u,bonus,opt.restore,id,off,positions,h);
        }
        if(flip)for(auto& x:out.blocks) std::swap(x.row,x.col);
        return out;
    }
    static Result solve(Seq a,Seq b,Seq wa,Seq wb,int k,int u,I64 bonus=0) {
        return solve(a,b,wa,wb,k,u,bonus,Options{});
    }
    static Result solve(std::string_view a,std::string_view b,Seq wa,Seq wb,int k,int u,I64 bonus,Options opt) {
        if(wa.size()!=a.size() || wb.size()!=b.size()) throw std::invalid_argument("weight lengths do not match");
        if(!possible(a.size(),b.size(),k,u,opt))return {};
        return solve(byte_symbols(a),byte_symbols(b),wa,wb,k,u,bonus,opt);
    }
    static Result solve(std::string_view a,std::string_view b,Seq wa,Seq wb,int k,int u,I64 bonus=0) {
        return solve(a,b,wa,wb,k,u,bonus,Options{});
    }
    // Unit reward per matched position, zero opening bonus. Returned score is
    // the largest total block length, not the number of blocks.
    static Result longest(Seq a,Seq b,int k,int u,Options opt) {
        if(!possible(a.size(),b.size(),k,u,opt))return {};
        return solve(a,b,std::vector<I64>(a.size(),1),std::vector<I64>(b.size(),0),k,u,0,opt);
    }
    static Result longest(Seq a,Seq b,int k,int u) { return longest(a,b,k,u,Options{}); }
    static Result longest(std::string_view a,std::string_view b,int k,int u,Options opt) {
        if(!possible(a.size(),b.size(),k,u,opt))return {};
        return longest(byte_symbols(a),byte_symbols(b),k,u,opt);
    }
    static Result longest(std::string_view a,std::string_view b,int k,int u) {
        return longest(a,b,k,u,Options{});
    }
};
} // namespace eez::fast
