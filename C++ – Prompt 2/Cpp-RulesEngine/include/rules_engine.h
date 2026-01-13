#ifndef RULES_ENGINE_H
#define RULES_ENGINE_H

#include "rule.h"
#include "value.h"
#include <string>
#include <vector>
#include <map>
#include <memory>

namespace RulesEngine {

/**
 * Decision result from rule evaluation
 */
struct Decision {
    bool approved;
    std::string reason;
    std::vector<std::string> matched_rules;
    std::vector<std::string> failed_rules;
    
    Decision() : approved(false) {}
};

/**
 * Rules Engine - evaluates rules against input context
 */
class RulesEngine {
public:
    RulesEngine();
    ~RulesEngine() = default;
    
    // Non-copyable, movable
    RulesEngine(const RulesEngine&) = delete;
    RulesEngine& operator=(const RulesEngine&) = delete;
    RulesEngine(RulesEngine&&) noexcept = default;
    RulesEngine& operator=(RulesEngine&&) noexcept = default;
    
    /**
     * Add a rule to the engine
     */
    void addRule(std::shared_ptr<Rule> rule);
    
    /**
     * Remove a rule by name
     */
    bool removeRule(const std::string& name);
    
    /**
     * Get a rule by name
     */
    std::shared_ptr<Rule> getRule(const std::string& name) const;
    
    /**
     * Evaluate all rules against context
     */
    Decision evaluate(const Context& context) const;
    
    /**
     * Evaluate a specific rule by name
     */
    bool evaluateRule(const std::string& rule_name, const Context& context) const;
    
    /**
     * Get all rule names
     */
    std::vector<std::string> getRuleNames() const;
    
    /**
     * Clear all rules
     */
    void clear();
    
    /**
     * Get number of rules
     */
    size_t getRuleCount() const { return rules_.size(); }
    
private:
    std::map<std::string, std::shared_ptr<Rule>> rules_;
};

} // namespace RulesEngine

#endif /* RULES_ENGINE_H */
