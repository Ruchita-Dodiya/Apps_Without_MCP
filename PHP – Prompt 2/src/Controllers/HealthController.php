<?php

namespace App\Controllers;

use App\Core\Response;

class HealthController
{
    public function check(array $params = []): void
    {
        Response::success([
            'status' => 'healthy',
            'timestamp' => date('Y-m-d H:i:s'),
            'service' => 'Payment Processor',
        ]);
    }
}
