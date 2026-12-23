#include "deusfx/transaction.hpp"
#include <stdexcept>
#include <iostream>
using namespace deusfx;
static bool ok(const Result<std::size_t>& r){return std::holds_alternative<std::size_t>(r);}
static void check(bool b){if(!b) throw std::runtime_error("check failed");}
int main(int argc,char** argv){try{
 if(argc!=2)return 1;
 std::string c=argv[1]; TransactionEngine t;
 Value a=std::int64_t{1}, b=std::int64_t{2};
 if(c=="composite") {check(ok(t.commit({{"a",a},{"b",b},{"a",b}})));check(t.state().size()==2&&t.state().at("a")==b);check(ok(t.undo())&&t.state().empty());check(ok(t.redo())&&t.state().size()==2);}
 else if(c=="rollback") {check(ok(t.commit({{"a",a}})));check(!ok(t.commit({{"a",b},{"missing",std::nullopt}})));check(t.state().at("a")==a&&t.undo_count()==1);check(!ok(t.commit({{"",b}})));check(!ok(t.commit({})));}
 else if(c=="history") {TransactionEngine h(1);check(ok(h.commit({{"a",a}})));check(ok(h.commit({{"a",b}})));check(h.undo_count()==1&&ok(h.undo())&&!ok(h.undo()));check(ok(h.commit({{"b",b}}))&&!ok(h.redo()));TransactionEngine z(0);check(ok(z.commit({{"a",a}}))&&!ok(z.undo()));}
 else if(c=="validation") {bool reject=false;TransactionEngine v(4,[&](const auto& s){if(reject)throw std::runtime_error("validator");return !s.contains("bad");});check(ok(v.commit({{"a",a}})));check(!ok(v.commit({{"bad",b}})));reject=true;check(!ok(v.undo())&&v.state().size()==1&&v.undo_count()==1);reject=false;check(ok(v.undo()));reject=true;check(!ok(v.redo())&&v.redo_count()==1);}
 else if(c=="changes") {check(ok(t.commit({{"a",a}})));check(!t.last_changes()[0].before&&t.last_changes()[0].after==a);check(ok(t.commit({{"a",std::nullopt}})));check(t.state().empty()&&t.last_changes()[0].before==a);check(ok(t.undo())&&t.last_changes()[0].after==a);}
 else return 1;
 return 0;}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
