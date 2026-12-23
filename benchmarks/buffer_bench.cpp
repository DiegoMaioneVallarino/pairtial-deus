#include <deusfx/buffer.hpp>
#include <chrono>
#include <iostream>
using namespace deusfx;
template<class B> void run(const char* name){ auto start=std::chrono::steady_clock::now(); B b(1000000); for(std::size_t i=0;i<b.size();++i)b.set(i,{double(i),2,3}); double sum=0; for(std::size_t i=0;i<b.size();++i)sum+=b.at(i).x; std::cout<<name<<" ms="<<std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count()<<" checksum="<<sum<<'\n'; }
int main(){run<PositionAoS>("AoS");run<PositionSoA>("SoA");}
