<?php

namespace App\Core;

use Firebase\JWT\JWT;
use Firebase\JWT\Key;

class JWT
{
    public static function encode(array $payload): string
    {
        $secret = Config::get('jwt.secret');
        $algorithm = Config::get('jwt.algorithm');
        $expiration = Config::get('jwt.expiration');

        $payload['iat'] = time();
        $payload['exp'] = time() + $expiration;

        return JWT::encode($payload, $secret, $algorithm);
    }

    public static function decode(string $token): array
    {
        try {
            $secret = Config::get('jwt.secret');
            $algorithm = Config::get('jwt.algorithm');
            
            $decoded = JWT::decode($token, new Key($secret, $algorithm));
            return (array) $decoded;
        } catch (\Exception $e) {
            throw new \Exception('Invalid or expired token');
        }
    }

    public static function getTokenFromHeader(): ?string
    {
        $headers = getallheaders();
        
        if (isset($headers['Authorization'])) {
            $authHeader = $headers['Authorization'];
            if (preg_match('/Bearer\s+(.*)$/i', $authHeader, $matches)) {
                return $matches[1];
            }
        }
        
        return null;
    }
}
