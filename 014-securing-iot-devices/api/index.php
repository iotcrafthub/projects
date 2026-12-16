<?php
// Signed requests: the secret itself never travels. Run: php -S 127.0.0.1:8000 index.php  (behind HTTPS)
// keys.json: {"garden": ["current-secret", "previous-secret"]}   <- two keys = rotation without downtime
$keys = json_decode((string) file_get_contents(__DIR__ . '/keys.json'), true) ?: [];

function deny(string $why): never {
    error_log("denied: $why");              // details for you, not for the caller
    http_response_code(401);
    exit('{"error":"unauthorized"}');
}

header('Content-Type: application/json');
$device = $_SERVER['HTTP_X_DEVICE'] ?? '';
$time   = $_SERVER['HTTP_X_TIME'] ?? '';
$sig    = $_SERVER['HTTP_X_SIGNATURE'] ?? '';
$body   = (string) file_get_contents('php://input');

if (!isset($keys[$device])) deny('unknown device');
if (!ctype_digit($time) || abs(time() - (int) $time) > 60) deny('old or missing timestamp');

$valid = false;
foreach ($keys[$device] as $secret) {
    $want = hash_hmac('sha256', "$device.$time.$body", $secret);
    if (hash_equals($want, $sig)) $valid = true;
}
if (!$valid) deny('bad signature');

echo '{"ok":true}';
