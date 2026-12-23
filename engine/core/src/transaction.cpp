#include "deusfx/transaction.hpp"
#include <utility>
namespace deusfx {
namespace {
Error invalid(const char* msg) { return {ErrorCode::invalid_argument,msg}; }
struct Guard { bool& busy; explicit Guard(bool& b):busy(b){busy=true;} ~Guard(){busy=false;} };
std::optional<Value> lookup(const TransactionEngine::State& s,const std::string& k) {
    auto i=s.find(k); return i==s.end()?std::nullopt:std::optional<Value>(i->second);
}
}
TransactionEngine::TransactionEngine(std::size_t limit, Validator validator):limit_(limit),validator_(std::move(validator)) {}
Result<std::size_t> TransactionEngine::commit(const std::vector<Edit>& edits) {
    if(busy_) return invalid("reentrant transaction");
    Guard guard(busy_);
    if(edits.empty()) return invalid("empty transaction");
    try {
        State next=state_;
        std::map<std::string,bool> touched;
        for(const auto& e:edits) {
            if(e.key.empty()) return invalid("empty key");
            touched[e.key]=true;
            if(e.value) next.insert_or_assign(e.key,*e.value);
            else if(!next.erase(e.key)) return invalid("missing key");
        }
        std::vector<Change> changes;
        for(const auto& [key,unused]:touched) {
            (void)unused;
            changes.push_back({key,lookup(state_,key),lookup(next,key)});
        }
        if(validator_ && !validator_(next)) return invalid("validation rejected transaction");
        if(limit_) {
            Entry entry{state_,next,changes};
            undo_.push_back(std::move(entry));
            if(undo_.size()>limit_) undo_.erase(undo_.begin());
        }
        state_.swap(next); changes_.swap(changes); redo_.clear();
        return changes_.size();
    } catch(...) { return Error{ErrorCode::internal_error,"transaction preparation failed"}; }
}
Result<std::size_t> TransactionEngine::replay(bool reverse) {
    if(busy_) return invalid("reentrant transaction");
    Guard guard(busy_);
    auto& from=reverse?undo_:redo_; auto& to=reverse?redo_:undo_;
    if(from.empty()) return invalid("history empty");
    try {
        const auto& entry=from.back();
        State next=reverse?entry.before:entry.after;
        auto changes=entry.changes;
        if(reverse) for(auto& c:changes) std::swap(c.before,c.after);
        if(validator_ && !validator_(next)) return invalid("validation rejected replay");
        to.push_back(entry);
        state_.swap(next); changes_.swap(changes); from.pop_back();
        return changes_.size();
    } catch(...) { return Error{ErrorCode::internal_error,"history preparation failed"}; }
}
Result<std::size_t> TransactionEngine::undo(){return replay(true);}
Result<std::size_t> TransactionEngine::redo(){return replay(false);}
}
