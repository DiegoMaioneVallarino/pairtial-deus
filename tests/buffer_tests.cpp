#include <deusfx/buffer.hpp>
#include <iostream>
#include <string_view>
using namespace deusfx;
#define CHECK(x) do { if(!(x)) throw std::runtime_error(#x); } while(false)
template<class E,class F> void rejects(F f){try{f();}catch(const E&){return;}throw std::runtime_error("expected exception");}
int main(int argc,char** argv){try{
    std::string_view c=argc>1?argv[1]:"";
    if(c=="bounds") { TypedBuffer<int> b(0); CHECK(b.size()==0); rejects<std::out_of_range>([&]{b.at(0);}); rejects<std::out_of_range>([&]{b.view(1,0);}); TypedBuffer<int> a(4); rejects<std::out_of_range>([&]{a.view(3,2);}); rejects<std::length_error>([]{TypedBuffer<double> huge(SIZE_MAX);}); }
    else if(c=="lifetime") { auto budget=std::make_shared<MemoryBudget>(); { auto v=[&]{TypedBuffer<int> b(4,budget); b.set(2,42); auto v=b.view(2,1); rejects<std::logic_error>([&]{b.set(2,3);}); auto moved=std::move(b); CHECK(b.size()==0); CHECK(moved.at(2)==42); return v;}(); CHECK(v.at(0)==42); CHECK(budget->stats().bytes==4*sizeof(int)); } CHECK(budget->stats().bytes==0); }
    else if(c=="budget") { auto b=std::make_shared<MemoryBudget>(64); {TypedBuffer<double> a(8,b); CHECK(a.aligned()); rejects<std::bad_alloc>([&]{TypedBuffer<int> z(1,b);}); CHECK(b->stats().bytes==64); CHECK(b->stats().peak==64); } CHECK(b->stats().bytes==0); rejects<std::bad_alloc>([&]{PositionSoA p(4,b);}); CHECK(b->stats().bytes==0); }
    else if(c=="layouts") { PositionAoS a(1000000); PositionSoA s(1000000); CHECK(a.aligned()); for(std::size_t i=0;i<a.size();++i){Position p{double(i),2,3};a.set(i,p);s.set(i,p);} CHECK(a.at(999999).x==s.at(999999).x); CHECK(s.at(0).z==3); }
    else return 2;
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
