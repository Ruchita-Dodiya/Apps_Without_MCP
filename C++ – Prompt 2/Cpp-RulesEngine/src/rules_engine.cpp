#include "../include/rules_engine.h"
#include "../include/exceptions.h"
#include <sstream>

namespace RulesEngine {

RulesEngine::RulesEngine() {}

void RulesEngine::addRule(std::shared_ptr<Rule> rule) {
    if (!rule) {
        throw InvalidInputException("Cannot add null rule");
    }
    
    rules_[rule->getName()] = rule;
}

bool RulesEngine::removeRule(const std::string& name) {
    auto it = rules_.find(name);
    if (it != rules_.end()) {
        rules_.erase(it);
        return true;
    }
    return false;
}

std::shared_ptr<Rule> RulesEngine::getRule(const std::string& name) const {
    auto it = rules_.find(name);
    if (it != rules_.end()) {
        return it->second;
    }
    return nullptr;
}

Decision RulesEngine::evaluate(const Context& context) const {
    Decision decision;
    decision.approved = true; // Default to approved
    
    std::ostringstream reason_stream;
    
    for (const auto& pair : rules_) {
        const std::string& rule_name = pair.first;
        const auto& rule = pair.second;
        
        bool result = rule->evaluate(context);
        
        if (result) {
            decision.matched_rules.push_back(rule_name);
            reason_stream << "Rule '" << rule_name << "' passed";
            if (!rule->getDescription().empty()) {
                reason_stream << ": " << rule->getDescription();
            }
            reason_stream << "; ";
        } else {
            decision.failed_rules.push_back(rule_name);
            decision.approved = false; // Any failed rule fails the decision
            reason_stream << "Rule '" << rule_name << "' failed";
            if (!rule->getDescription().empty()) {
                reason_stream << ": " << rule->getDescription();
            }
            reason_stream << "; ";
        }
    }
    
    decision.reason = reason_stream.str();
    if (decision.reason.length() > 2) {
        decision.reason = decision.reason.substr(0, decision.reason.length() - 2); // Remove trailing "; "
    }
    
    return decision;
}

bool RulesEngine::evaluateRule(const std::string& rule_name, const Context& context) const {
    auto rule = getRule(rule_name);
    if (!rule) {
        throw RuleEvaluationException("Rule not found: " + rule_name, rule_name);
    }
    return rule->evaluate(context);
}

std::vector<std::string> RulesEngine::getRuleNames() const {
    std::vector<std::string> names;
    names.reserve(rules_.size());
    for (const auto& pair : rules_) {
        names.push_back(pair.first);
    }
    return names;
}

void RulesEngine::clear() {
    rules_.clear();
}

} // namespace RulesEngine
