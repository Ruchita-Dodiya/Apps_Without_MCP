#include "../include/config_parser.h"
#include "../include/exceptions.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <regex>

namespace RulesEngine {

ConfigParser::ConfigParser() {}

void ConfigParser::loadFromFile(const std::string& filename, RulesEngine& engine) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw ConfigurationException("Failed to open configuration file: " + filename, filename);
    }
    
    std::ostringstream content;
    content << file.rdbuf();
    file.close();
    
    loadFromString(content.str(), engine);
}

void ConfigParser::loadFromString(const std::string& config, RulesEngine& engine) {
    auto rules_config = parseConfig(config);
    
    for (const auto& rule_config : rules_config) {
        try {
            auto rule = parseRule(rule_config);
            if (rule) {
                engine.addRule(rule);
            }
        } catch (const std::exception& e) {
            throw ConfigurationException("Failed to parse rule: " + std::string(e.what()));
        }
    }
}

std::shared_ptr<Rule> ConfigParser::parseRule(const std::map<std::string, Value>& rule_config) {
    if (rule_config.find("name") == rule_config.end()) {
        throw ConfigurationException("Rule must have a 'name' field");
    }
    
    if (rule_config.find("type") == rule_config.end()) {
        throw ConfigurationException("Rule must have a 'type' field");
    }
    
    std::string name = rule_config.at("name").asString();
    std::string type = rule_config.at("type").asString();
    
    // Create a config map without name and type
    std::map<std::string, Value> config;
    for (const auto& pair : rule_config) {
        if (pair.first != "name" && pair.first != "type") {
            config[pair.first] = pair.second;
        }
    }
    
    return RuleFactory::createRule(type, name, config);
}

std::vector<std::map<std::string, Value>> ConfigParser::parseConfig(const std::string& content) {
    std::vector<std::map<std::string, Value>> rules;
    
    std::istringstream stream(content);
    std::string line;
    int line_num = 0;
    
    while (std::getline(stream, line)) {
        line_num++;
        
        // Trim whitespace
        line.erase(0, line.find_first_not_of(" \t\r\n"));
        line.erase(line.find_last_not_of(" \t\r\n") + 1);
        
        // Skip empty lines and comments
        if (line.empty() || line[0] == '#' || line[0] == ';') {
            continue;
        }
        
        try {
            auto rule_config = parseLine(line);
            if (!rule_config.empty()) {
                rules.push_back(rule_config);
            }
        } catch (const std::exception& e) {
            throw ConfigurationException("Error parsing line " + std::to_string(line_num) + ": " + e.what());
        }
    }
    
    return rules;
}

std::map<std::string, Value> ConfigParser::parseLine(const std::string& line) {
    std::map<std::string, Value> config;
    
    // Simple parser for key:value pairs
    // Format: name:value,field:value,type:value
    std::regex pair_regex(R"((\w+):([^,]+))");
    std::sregex_iterator iter(line.begin(), line.end(), pair_regex);
    std::sregex_iterator end;
    
    for (; iter != end; ++iter) {
        const std::smatch& match = *iter;
        std::string key = match[1].str();
        std::string value_str = match[2].str();
        
        // Trim value
        value_str.erase(0, value_str.find_first_not_of(" \t"));
        value_str.erase(value_str.find_last_not_of(" \t") + 1);
        
        // Remove quotes if present
        if (value_str.length() >= 2 && 
            ((value_str[0] == '"' && value_str[value_str.length()-1] == '"') ||
             (value_str[0] == '\'' && value_str[value_str.length()-1] == '\''))) {
            value_str = value_str.substr(1, value_str.length() - 2);
        }
        
        config[key] = extractValue(value_str);
    }
    
    return config;
}

Value ConfigParser::extractValue(const std::string& str) {
    return Value::fromString(str);
}

} // namespace RulesEngine
