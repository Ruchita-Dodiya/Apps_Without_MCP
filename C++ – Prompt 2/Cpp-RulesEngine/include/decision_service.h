#ifndef DECISION_SERVICE_H
#define DECISION_SERVICE_H

#include "rules_engine.h"
#include "config_parser.h"
#include "value.h"
#include <string>
#include <memory>

namespace RulesEngine {

/**
 * Decision Service - high-level service for rule evaluation
 * Handles configuration loading and decision making
 */
class DecisionService {
public:
    DecisionService();
    explicit DecisionService(const std::string& config_file);
    ~DecisionService() = default;
    
    // Non-copyable, movable
    DecisionService(const DecisionService&) = delete;
    DecisionService& operator=(const DecisionService&) = delete;
    DecisionService(DecisionService&&) noexcept = default;
    DecisionService& operator=(DecisionService&&) noexcept = default;
    
    /**
     * Load configuration from file
     */
    void loadConfiguration(const std::string& config_file);
    
    /**
     * Load configuration from string
     */
    void loadConfigurationFromString(const std::string& config);
    
    /**
     * Make a decision based on input data
     */
    Decision makeDecision(const std::map<std::string, Value>& input_data) const;
    
    /**
     * Make a decision based on context
     */
    Decision makeDecision(const Context& context) const;
    
    /**
     * Get the rules engine
     */
    RulesEngine& getEngine() { return engine_; }
    const RulesEngine& getEngine() const { return engine_; }
    
    /**
     * Reload configuration
     */
    void reload();
    
    /**
     * Get configuration file path
     */
    const std::string& getConfigFile() const { return config_file_; }
    
private:
    RulesEngine engine_;
    ConfigParser parser_;
    std::string config_file_;
};

} // namespace RulesEngine

#endif /* DECISION_SERVICE_H */
