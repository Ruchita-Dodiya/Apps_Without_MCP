<?php

namespace App\Middleware;

use App\Core\Response;

class ValidationMiddleware
{
    private array $rules;

    public function __construct(array $rules)
    {
        $this->rules = $rules;
    }

    public function handle(): bool
    {
        $data = $this->getRequestData();
        $errors = [];

        foreach ($this->rules as $field => $fieldRules) {
            $value = $data[$field] ?? null;
            $fieldErrors = $this->validateField($field, $value, $fieldRules);
            
            if (!empty($fieldErrors)) {
                $errors[$field] = $fieldErrors;
            }
        }

        if (!empty($errors)) {
            Response::error('Validation failed', 422, $errors);
            return false;
        }

        return true;
    }

    private function validateField(string $field, $value, array $rules): array
    {
        $errors = [];

        foreach ($rules as $rule) {
            if ($rule === 'required' && ($value === null || $value === '')) {
                $errors[] = "The {$field} field is required";
            } elseif ($rule === 'email' && $value !== null && !filter_var($value, FILTER_VALIDATE_EMAIL)) {
                $errors[] = "The {$field} field must be a valid email";
            } elseif (strpos($rule, 'min:') === 0) {
                $min = (int) substr($rule, 4);
                if ($value !== null && strlen($value) < $min) {
                    $errors[] = "The {$field} field must be at least {$min} characters";
                }
            } elseif (strpos($rule, 'max:') === 0) {
                $max = (int) substr($rule, 4);
                if ($value !== null && strlen($value) > $max) {
                    $errors[] = "The {$field} field must not exceed {$max} characters";
                }
            }
        }

        return $errors;
    }

    private function getRequestData(): array
    {
        $method = $_SERVER['REQUEST_METHOD'];
        
        if ($method === 'GET') {
            return $_GET;
        }
        
        $input = file_get_contents('php://input');
        $data = json_decode($input, true);
        
        return $data ?? [];
    }
}
