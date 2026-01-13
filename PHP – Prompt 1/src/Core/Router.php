<?php

namespace App\Core;

class Router
{
    private array $routes = [];
    private array $middlewares = [];

    public function get(string $path, $handler, array $middlewares = []): void
    {
        $this->addRoute('GET', $path, $handler, $middlewares);
    }

    public function post(string $path, $handler, array $middlewares = []): void
    {
        $this->addRoute('POST', $path, $handler, $middlewares);
    }

    public function put(string $path, $handler, array $middlewares = []): void
    {
        $this->addRoute('PUT', $path, $handler, $middlewares);
    }

    public function delete(string $path, $handler, array $middlewares = []): void
    {
        $this->addRoute('DELETE', $path, $handler, $middlewares);
    }

    private function addRoute(string $method, string $path, $handler, array $middlewares): void
    {
        $this->routes[] = [
            'method' => $method,
            'path' => $path,
            'handler' => $handler,
            'middlewares' => $middlewares,
        ];
    }

    public function dispatch(): void
    {
        $method = $_SERVER['REQUEST_METHOD'];
        $uri = parse_url($_SERVER['REQUEST_URI'], PHP_URL_PATH);
        $uri = rtrim($uri, '/') ?: '/';

        foreach ($this->routes as $route) {
            if ($route['method'] === $method && $this->matchRoute($route['path'], $uri)) {
                // Execute middlewares
                foreach ($route['middlewares'] as $middleware) {
                    $middlewareInstance = is_object($middleware) 
                        ? $middleware 
                        : new $middleware();
                    if (!$middlewareInstance->handle()) {
                        return;
                    }
                }

                // Execute handler
                $this->callHandler($route['handler'], $this->extractParams($route['path'], $uri));
                return;
            }
        }

        http_response_code(404);
        echo json_encode(['error' => 'Route not found']);
    }

    private function matchRoute(string $routePath, string $uri): bool
    {
        $routePattern = preg_replace('/\{[^}]+\}/', '([^/]+)', $routePath);
        $routePattern = '#^' . $routePattern . '$#';
        return preg_match($routePattern, $uri);
    }

    private function extractParams(string $routePath, string $uri): array
    {
        preg_match_all('/\{([^}]+)\}/', $routePath, $paramNames);
        preg_match('#^' . preg_replace('/\{[^}]+\}/', '([^/]+)', $routePath) . '$#', $uri, $matches);
        
        array_shift($matches);
        $params = [];
        
        foreach ($paramNames[1] as $index => $name) {
            $params[$name] = $matches[$index] ?? null;
        }
        
        return $params;
    }

    private function callHandler($handler, array $params): void
    {
        if (is_array($handler)) {
            [$class, $method] = $handler;
            $instance = new $class();
            
            // Check if method accepts parameters
            $reflection = new \ReflectionMethod($class, $method);
            $paramCount = $reflection->getNumberOfParameters();
            
            if ($paramCount > 0) {
                $instance->$method($params);
            } else {
                $instance->$method();
            }
        } elseif (is_callable($handler)) {
            $handler($params);
        }
    }
}
