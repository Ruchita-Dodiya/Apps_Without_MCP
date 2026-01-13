<?php

namespace App\Services;

use App\Core\Logger;

class AccessRuleValidator
{
    private Logger $logger;

    public function __construct()
    {
        $this->logger = Logger::getInstance();
    }

    /**
     * Validate access rules for a feature flag
     */
    public function validate(array $rules, array $context = []): bool
    {
        if (empty($rules)) {
            return true; // No rules means access allowed
        }

        // If rules is a simple boolean, return it
        if (is_bool($rules)) {
            return $rules;
        }

        // Handle different rule types
        foreach ($rules as $ruleType => $ruleValue) {
            if (!$this->validateRule($ruleType, $ruleValue, $context)) {
                $this->logger->debug('Access rule validation failed', [
                    'rule_type' => $ruleType,
                    'rule_value' => $ruleValue,
                    'context' => $context,
                ]);
                return false;
            }
        }

        return true;
    }

    /**
     * Validate a single rule
     */
    private function validateRule(string $ruleType, $ruleValue, array $context): bool
    {
        switch ($ruleType) {
            case 'enabled':
                return (bool) $ruleValue;

            case 'percentage':
                return $this->validatePercentage($ruleValue, $context);

            case 'users':
                return $this->validateUsers($ruleValue, $context);

            case 'roles':
                return $this->validateRoles($ruleValue, $context);

            case 'environments':
                return $this->validateEnvironments($ruleValue, $context);

            case 'date_range':
                return $this->validateDateRange($ruleValue);

            case 'custom':
                return $this->validateCustom($ruleValue, $context);

            default:
                $this->logger->warning('Unknown rule type', ['rule_type' => $ruleType]);
                return false;
        }
    }

    /**
     * Validate percentage rollout
     */
    private function validatePercentage(int $percentage, array $context): bool
    {
        if ($percentage <= 0) {
            return false;
        }

        if ($percentage >= 100) {
            return true;
        }

        // Use user ID or IP address for consistent hashing
        $identifier = $context['user_id'] ?? $context['ip'] ?? $_SERVER['REMOTE_ADDR'] ?? 'default';
        $hash = crc32($identifier . $context['feature_name'] ?? '');
        $bucket = abs($hash) % 100;

        return $bucket < $percentage;
    }

    /**
     * Validate user whitelist
     */
    private function validateUsers(array $userIds, array $context): bool
    {
        if (!isset($context['user_id'])) {
            return false;
        }

        return in_array($context['user_id'], $userIds);
    }

    /**
     * Validate role-based access
     */
    private function validateRoles(array $roles, array $context): bool
    {
        if (!isset($context['user_role'])) {
            return false;
        }

        return in_array($context['user_role'], $roles);
    }

    /**
     * Validate environment-based access
     */
    private function validateEnvironments(array $environments, array $context): bool
    {
        $currentEnv = $context['environment'] ?? \App\Core\Config::get('app.env', 'development');
        return in_array($currentEnv, $environments);
    }

    /**
     * Validate date range
     */
    private function validateDateRange(array $dateRange): bool
    {
        $now = time();
        
        if (isset($dateRange['start'])) {
            $start = strtotime($dateRange['start']);
            if ($now < $start) {
                return false;
            }
        }

        if (isset($dateRange['end'])) {
            $end = strtotime($dateRange['end']);
            if ($now > $end) {
                return false;
            }
        }

        return true;
    }

    /**
     * Validate custom rule (closure or function)
     */
    private function validateCustom($customRule, array $context): bool
    {
        if (is_callable($customRule)) {
            return (bool) call_user_func($customRule, $context);
        }

        return false;
    }
}
