<?php

namespace App\Core;

class ErrorHandler
{
    public static function register(): void
    {
        set_error_handler([self::class, 'handleError']);
        set_exception_handler([self::class, 'handleException']);
    }

    public static function handleError(int $severity, string $message, string $file, int $line): bool
    {
        if (!(error_reporting() & $severity)) {
            return false;
        }

        $isProduction = Config::get('app.env') === 'production';
        
        http_response_code(500);
        echo json_encode([
            'error' => 'Internal Server Error',
            'message' => $isProduction ? 'An error occurred' : $message,
            'file' => $isProduction ? null : $file,
            'line' => $isProduction ? null : $line,
        ]);

        return true;
    }

    public static function handleException(\Throwable $exception): void
    {
        $isProduction = Config::get('app.env') === 'production';
        
        $statusCode = method_exists($exception, 'getStatusCode') 
            ? $exception->getStatusCode() 
            : 500;

        http_response_code($statusCode);
        
        echo json_encode([
            'error' => $exception->getMessage() ?: 'Internal Server Error',
            'message' => $isProduction && $statusCode === 500 
                ? 'An error occurred' 
                : $exception->getMessage(),
            'trace' => $isProduction ? null : $exception->getTraceAsString(),
        ]);
    }
}
