#include "deusfx/attribute_ops.hpp"
#include <algorithm>
#include <cmath>
#include <unordered_map>
namespace deusfx {
namespace { Error bad(const char* s){return {ErrorCode::invalid_argument,s};} }
Result<Geometry> fill_attribute(const Geometry& g,const std::string& n,const Value& v){
    auto a=g.attributes().find(n); if(a==g.attributes().end()||kind(v)!=kind(a->second.default_value)) return bad("invalid attribute or type");
    Geometry out=g; auto r=out.replace_attribute(n,std::vector<Value>(g.points().size(),v));
    if(auto e=std::get_if<Error>(&r)) return *e; return out;
}
Result<Geometry> map_real_attribute(const Geometry& g,const std::string& n,double m,double b){
    auto a=g.attributes().find(n); if(a==g.attributes().end()||kind(a->second.default_value)!=ValueKind::real||!std::isfinite(m)||!std::isfinite(b)) return bad("invalid real mapping");
    std::vector<Value> values; values.reserve(g.points().size());
    for(const auto& v:a->second.values){double x=std::get<double>(v)*m+b; if(!std::isfinite(x)) return bad("nonfinite mapping"); values.emplace_back(x);}
    Geometry out=g; auto r=out.replace_attribute(n,std::move(values)); if(auto e=std::get_if<Error>(&r)) return *e; return out;
}
Result<AttributeStats> attribute_stats(const Geometry& g,const std::string& n){
    auto a=g.attributes().find(n); if(a==g.attributes().end()||kind(a->second.default_value)!=ValueKind::real||a->second.values.empty()) return bad("expected nonempty real attribute");
    double lo=std::get<double>(a->second.values.front()),hi=lo,mean=0; std::size_t count=0;
    for(const auto& v:a->second.values){double x=std::get<double>(v); if(!std::isfinite(x)) return bad("nonfinite attribute"); lo=std::min(lo,x);hi=std::max(hi,x); ++count; mean=std::lerp(mean,x,1.0/static_cast<double>(count));}
    return AttributeStats{count,lo,hi,mean};
}
Result<Geometry> transfer_attribute(const Geometry& source,const Geometry& target,const std::string& n){
    auto a=source.attributes().find(n); if(a==source.attributes().end()) return bad("unknown source attribute");
    std::unordered_map<PointId,std::size_t,IdHash<PointTag>> indices;
    for(std::size_t i=0;i<source.points().size();++i) indices.emplace(source.points()[i].id,i);
    std::vector<Value> values; values.reserve(target.points().size());
    for(const auto& p:target.points()){auto i=indices.find(p.id);if(i==indices.end()) return bad("unmatched target point");values.push_back(a->second.values[i->second]);}
    Geometry out=target; if(!out.attributes().contains(n)){auto r=out.add_attribute(n,a->second.default_value);if(auto e=std::get_if<Error>(&r)) return *e;}
    auto r=out.replace_attribute(n,std::move(values));if(auto e=std::get_if<Error>(&r)) return *e;return out;
}
}
