<?php
// Run:  composer install  &&  API_KEY=change-me php -S 0.0.0.0:8000 index.php
require __DIR__ . '/vendor/autoload.php';

$db = new PDO('sqlite:' . __DIR__ . '/readings.db');
$db->setAttribute(PDO::ATTR_ERRMODE, PDO::ERRMODE_EXCEPTION);
$db->setAttribute(PDO::ATTR_DEFAULT_FETCH_MODE, PDO::FETCH_ASSOC);
$db->exec('CREATE TABLE IF NOT EXISTS readings (
  id INTEGER PRIMARY KEY, device TEXT, temp REAL,
  created_at TEXT DEFAULT CURRENT_TIMESTAMP)');

function requireKey(): void {
    $expected = (string) getenv('API_KEY');
    $given = (string) Flight::request()->getHeader('X-API-Key');
    if ($expected === '' || !hash_equals($expected, $given)) {
        Flight::jsonHalt(['error' => 'invalid key'], 401);
    }
}

Flight::route('POST /api/readings', function () use ($db) {
    requireKey();
    $in = json_decode(Flight::request()->getBody(), true);
    $temp = $in['temp'] ?? null;
    $device = $in['device'] ?? '';
    if (!is_numeric($temp) || !is_string($device) || !preg_match('/^[\w-]{1,32}$/', $device)) {
        Flight::jsonHalt(['error' => 'device and temp required'], 422);
    }
    $st = $db->prepare('INSERT INTO readings (device, temp) VALUES (?, ?)');
    $st->execute([$device, (float) $temp]);
    Flight::json(['id' => (int) $db->lastInsertId()], 201);
});

Flight::route('GET /api/readings/latest', function () use ($db) {
    $row = $db->query('SELECT * FROM readings ORDER BY id DESC LIMIT 1')->fetch();
    if (!$row) {
        Flight::jsonHalt(['error' => 'no readings yet'], 404);
    }
    Flight::json($row);
});

Flight::route('GET /api/readings', function () use ($db) {
    $n = max(1, min(500, (int) (Flight::request()->query['limit'] ?? 60)));
    $st = $db->prepare('SELECT device, temp, created_at FROM readings ORDER BY id DESC LIMIT ?');
    $st->bindValue(1, $n, PDO::PARAM_INT);
    $st->execute();
    Flight::json(array_reverse($st->fetchAll()));   // oldest first, ready for a chart
});

Flight::route('GET /', function () {
    readfile(__DIR__ . '/dashboard.html');
});

Flight::start();
