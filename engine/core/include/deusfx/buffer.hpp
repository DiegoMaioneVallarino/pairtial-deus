#pragma once
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <new>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace deusfx {
struct MemoryStats { std::size_t bytes, peak, allocations; };
class MemoryBudget {
    std::size_t limit_, bytes_{}, peak_{}, allocations_{};
public:
    explicit MemoryBudget(std::size_t limit = std::numeric_limits<std::size_t>::max()) : limit_(limit) {}
    // External synchronization required, including destruction of shared views.
    void acquire(std::size_t n) {
        if (n > limit_ - bytes_) throw std::bad_alloc{};
        bytes_ += n; if (bytes_ > peak_) peak_ = bytes_; ++allocations_;
    }
    void release(std::size_t n) noexcept { bytes_ -= n; }
    MemoryStats stats() const noexcept { return {bytes_, peak_, allocations_}; }
};
template<class T, std::size_t Alignment = 64> class TypedBuffer {
    static_assert(std::is_trivially_copyable_v<T> && std::is_trivially_default_constructible_v<T>);
    static_assert(Alignment >= alignof(T) && (Alignment & (Alignment-1)) == 0);
    struct Storage {
        T* data{}; std::size_t count{}, bytes{}; std::shared_ptr<MemoryBudget> budget;
        Storage(std::size_t n, std::shared_ptr<MemoryBudget> b) : count(n), budget(std::move(b)) {
            if (n > std::numeric_limits<std::size_t>::max()/sizeof(T)) throw std::length_error("buffer overflow");
            bytes = n*sizeof(T); if (!n) return;
            budget->acquire(bytes);
            try { data = static_cast<T*>(::operator new(bytes, std::align_val_t{Alignment})); std::uninitialized_value_construct_n(data,n); }
            catch (...) { if(data) ::operator delete(data,std::align_val_t{Alignment}); budget->release(bytes); throw; }
        }
        ~Storage() { if(data) { std::destroy_n(data,count); ::operator delete(data,std::align_val_t{Alignment}); budget->release(bytes); } }
        Storage(const Storage&) = delete;
    };
    std::shared_ptr<Storage> storage_;
public:
    class View {
        std::shared_ptr<const Storage> storage_; std::size_t offset_{}, count_{};
        friend class TypedBuffer;
        View(std::shared_ptr<const Storage> s,std::size_t o,std::size_t n):storage_(std::move(s)),offset_(o),count_(n){}
    public:
        std::size_t size() const noexcept { return count_; }
        T at(std::size_t i) const { if(i>=count_) throw std::out_of_range("view index"); return storage_->data[offset_+i]; }
    };
    explicit TypedBuffer(std::size_t n=0, std::shared_ptr<MemoryBudget> budget=std::make_shared<MemoryBudget>()) {
        if(!budget) throw std::invalid_argument("null budget"); storage_=std::make_shared<Storage>(n,std::move(budget));
    }
    TypedBuffer(const TypedBuffer&)=delete; TypedBuffer& operator=(const TypedBuffer&)=delete;
    TypedBuffer(TypedBuffer&&) noexcept=default; TypedBuffer& operator=(TypedBuffer&&) noexcept=default;
    std::size_t size() const noexcept { return storage_?storage_->count:0; }
    T at(std::size_t i) const { if(i>=size()) throw std::out_of_range("buffer index"); return storage_->data[i]; }
    void set(std::size_t i,T value) { if(i>=size()) throw std::out_of_range("buffer index"); if(!storage_.unique()) throw std::logic_error("published view pins immutable storage"); storage_->data[i]=value; }
    bool aligned() const noexcept { return !size() || reinterpret_cast<std::uintptr_t>(storage_->data)%Alignment==0; }
    View view(std::size_t offset,std::size_t count) const { if(offset>size() || count>size()-offset) throw std::out_of_range("view range"); return View(storage_,offset,count); }
};
struct Position { double x,y,z; };
using PositionAoS = TypedBuffer<Position>;
class PositionSoA {
    TypedBuffer<double> x_,y_,z_;
public:
    explicit PositionSoA(std::size_t n,std::shared_ptr<MemoryBudget> b=std::make_shared<MemoryBudget>()):x_(n,b),y_(n,b),z_(n,b){}
    std::size_t size() const noexcept { return x_.size(); }
    Position at(std::size_t i) const { return {x_.at(i),y_.at(i),z_.at(i)}; }
    void set(std::size_t i,Position p) { x_.set(i,p.x); y_.set(i,p.y); z_.set(i,p.z); }
};
}
