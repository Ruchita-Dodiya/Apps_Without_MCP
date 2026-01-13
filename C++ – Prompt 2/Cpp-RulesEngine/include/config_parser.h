#ifndef CONFIG_PARSER_H
#define CONFIG_PARSER_H

#include "rule.h"
#include "rules_engine.h"
#include <string>
#include <vector>
#include <map>

namespace RulesEngine {

/**
 * Configuration parser - loads rules from configuration files
 * Supports simplified JSON-like format
 */
class ConfigParser {
public:
    ConfigParser();
    ~ConfigParser() = default;
    
    /**
     * Load rules from configuration file
     */
    void loadFromFile(const std::string& filename, RulesEngine& engine);
    
    /**
     * Load rules from string
     */
    void loadFromString(const std::string& config, RulesEngine& engine);
    
    /**
     * Parse a single rule configuration
     */
    static std::shared_ptr<Rule> parseRule(const std::map<std::string, Value>& rule_config);
    
private:
    /**
     * Parse JSON-like configuration
     */
    std::vector<std::map<std::string, Value>> parseConfig(const std::string& content);
    
    /**
     * Parse a single line of simplified JSON
     */
    std::map<std::string, Value> parseLine(const std::string& line);
    
    /**
     * Extract value from string
     */
    Value extractValue(const std::string& str);
};

} // namespace RulesEngine

#endif /* CONFIG_PARSER_H */
