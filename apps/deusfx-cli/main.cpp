#include <deusfx/core.hpp>
#include <iostream>
#include <deusfx/project.hpp>
#include <charconv>
#include <stdexcept>
#include <iomanip>
template<class T> T take(deusfx::Result<T> r){if(auto e=std::get_if<deusfx::Error>(&r))throw std::runtime_error(e->message);return std::get<T>(std::move(r));}
int main(int argc, char** argv) {
    using namespace deusfx;
    try {
    if(argc>=3){std::string_view cmd=argv[1];
      if(cmd=="demo"&&argc==3){take(serialization::save_atomic(argv[2],take(encode_project(take(demo_project())))));return 0;}
      if(cmd=="inspect"||cmd=="run"){
        auto p=take(decode_project(take(serialization::load(argv[2]))));
        if(cmd=="inspect"&&argc==3){for(const auto& n:p.graph.nodes())std::cout<<n.id.value.str()<<' '<<n.descriptor.name<<'\n';std::cout<<"edges="<<p.graph.edges().size()<<'\n';return 0;}
        if(cmd=="run"&&(argc==3||argc==6)){
          EvaluationSession session;auto cook=[&]{auto r=take(session.run(p.graph,p.target,p.output));std::cout<<"result="<<std::setprecision(17)<<std::get<double>(r.value)<<" executed="<<r.evaluated_nodes<<" hits="<<r.cache_hits<<'\n';};
          cook();cook();if(argc==6){auto id=Uuid::parse(argv[3]);double v{};std::string_view text=argv[5];auto parsed=std::from_chars(text.data(),text.data()+text.size(),v);if(!id||parsed.ec!=std::errc{}||parsed.ptr!=text.data()+text.size())throw std::runtime_error("invalid override");take(p.graph.set_parameter({*id},argv[4],v));cook();}return 0;
        }
      }
    }
    const std::string_view arg = argc == 2 ? argv[1] : "";
    if (argc == 1 || arg == "--help") {
        std::cout << "Pairtial DeusFX\nUsage: deusfx-cli [--help|--version|--self-test]\n  demo FILE | inspect FILE | run FILE [NODE_UUID PARAM REAL]\n";
        return 0;
    }
    if (arg == "--version") { std::cout << "Pairtial DeusFX " << version() << '\n'; return 0; }
    if (arg == "--self-test") {
        auto result = self_check();
        if (auto* error = std::get_if<Error>(&result)) { log(std::cerr, Severity::error, error->message); return 1; }
        log(std::cout, Severity::info, "Core bootstrap check passed (CPU)");
        return 0;
    }
    log(std::cerr, Severity::error, "Invalid arguments; use --help");
    return 2;
    }catch(const std::exception& e){log(std::cerr,Severity::error,e.what());return 1;}
}
