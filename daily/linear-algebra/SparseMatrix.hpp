#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/SparseMatrix.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/SparseMatrix.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <numeric>
#include <tuple>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
class SparseMatrix {
public:
    struct Entry { std::size_t row, col; T value; };
    struct Cell { std::size_t col; T value; };
private:
    std::size_t cols_;
    std::vector<std::size_t> offsets_;
    std::vector<Cell> cells_;
    static std::size_t offset_count(std::size_t rows) {
        if(rows==std::numeric_limits<std::size_t>::max())
            throw std::length_error("CSR row offsets overflow");
        return rows+1;
    }
    SparseMatrix(std::size_t rows,std::size_t cols)
        : cols_(cols),offsets_(offset_count(rows)) {}
public:
    // Duplicate coordinates are folded in input order; explicit zeros may remain.
    template<class Add>
    SparseMatrix(std::size_t rows,std::size_t cols,std::vector<Entry> entries,Add add)
        : SparseMatrix(rows,cols) {
        for(const auto& e:entries)
            if(e.row>=rows||e.col>=cols) throw std::out_of_range("CSR entry");
        std::vector<std::size_t> order(entries.size());
        std::iota(order.begin(),order.end(),std::size_t{0});
        std::sort(order.begin(),order.end(),[&](std::size_t i,std::size_t j){
            return std::tuple{entries[i].row,entries[i].col,i}<
                   std::tuple{entries[j].row,entries[j].col,j};
        });
        std::size_t i=0;
        for(std::size_t r=0;r<rows;++r){
            while(i<order.size()&&entries[order[i]].row==r){
                auto& e=entries[order[i]];
                auto j=i+1;
                while(j<order.size()&&entries[order[j]].row==r&&entries[order[j]].col==e.col){
                    e.value=add(e.value,entries[order[j]].value);
                    ++j;
                }
                cells_.push_back({e.col,std::move(e.value)});
                i=j;
            }
            offsets_[r+1]=cells_.size();
        }
    }
    std::size_t rows() const { return offsets_.size()-1; }
    std::size_t cols() const { return cols_; }
    std::size_t stored() const { return cells_.size(); }
    std::span<const Cell> row(std::size_t r) const {
        if(r>=rows()) throw std::out_of_range("CSR row");
        return std::span<const Cell>(cells_).subspan(offsets_[r],offsets_[r+1]-offsets_[r]);
    }
    SparseMatrix transpose() const {
        SparseMatrix t(cols_,rows());
        for(const auto& cell:cells_) ++t.offsets_[cell.col+1];
        for(std::size_t i=1;i<t.offsets_.size();++i) t.offsets_[i]+=t.offsets_[i-1];
        auto next=t.offsets_;
        std::vector<std::pair<std::size_t,std::size_t>> permutation(cells_.size());
        for(std::size_t i=0;i<rows();++i)
            for(std::size_t k=offsets_[i];k<offsets_[i+1];++k)
                permutation[next[cells_[k].col]++]={i,k};
        t.cells_.reserve(cells_.size());
        for(const auto& [i,k]:permutation) t.cells_.push_back({i,cells_[k].value});
        return t;
    }
    template<class Add,class Mul>
    std::vector<T> multiply(std::span<const T> x,const T& zero,Add add,Mul mul) const {
        if(x.size()!=cols_) throw std::invalid_argument("CSR vector shape");
        std::vector<T> result(rows(),zero);
        for(std::size_t i=0;i<rows();++i)
            for(const auto& [j,v]:row(i)) result[i]=add(result[i],mul(v,x[j]));
        return result;
    }
    template<class Add,class Mul>
    std::vector<T> left_multiply(std::span<const T> x,const T& zero,Add add,Mul mul) const {
        if(x.size()!=rows()) throw std::invalid_argument("CSR vector shape");
        std::vector<T> result(cols_,zero);
        for(std::size_t i=0;i<rows();++i)
            for(const auto& [j,v]:row(i)) result[j]=add(result[j],mul(x[i],v));
        return result;
    }
};

} // namespace eez::daily
