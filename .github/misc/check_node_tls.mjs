// Exercise the release artifact directly. Loading the addon alone misses
// failures during key exchange, before the first TLS record is sent.
import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { createServer } from 'node:https';
import { createRequire } from 'node:module';
import { tmpdir } from 'node:os';
import { join } from 'node:path';

const dir = mkdtempSync(join(tmpdir(), 'longbridge-tls-'));
const openssl = (...args) => execFileSync('openssl', args, { cwd: dir, stdio: 'pipe' });
try {
    openssl('req', '-x509', '-newkey', 'rsa:2048', '-nodes', '-days', '1',
        '-subj', '/CN=Test CA', '-keyout', 'ca.key', '-out', 'ca.pem');
    openssl('req', '-new', '-newkey', 'rsa:2048', '-nodes', '-subj', '/CN=localhost',
        '-keyout', 'server.key', '-out', 'server.csr');
    writeFileSync(join(dir, 'ext'), 'subjectAltName=IP:127.0.0.1\n');
    openssl('x509', '-req', '-in', 'server.csr', '-CA', 'ca.pem', '-CAkey', 'ca.key',
        '-CAcreateserial', '-days', '1', '-extfile', 'ext', '-out', 'server.pem');

    process.env.SSL_CERT_FILE = join(dir, 'ca.pem');
    const { HttpClient } = createRequire(import.meta.url)('../../nodejs/longbridge.linux-arm64-gnu.node');
    const server = createServer({
        key: readFileSync(join(dir, 'server.key')),
        cert: readFileSync(join(dir, 'server.pem')),
        ecdhCurve: 'P-384',
        minVersion: 'TLSv1.3',
    }, (_req, res) => {
        res.end(JSON.stringify({ code: 0, message: 'ok', data: { ok: true } }));
    });
    await new Promise((resolve, reject) => server.once('error', reject).listen(0, '127.0.0.1', resolve));
    try {
        const url = `https://127.0.0.1:${server.address().port}`;
        const client = HttpClient.fromApikey('test', 'test', 'test', url);
        assert.deepEqual(await client.request('GET', '/probe'), { ok: true });
    } finally {
        server.close();
        server.closeAllConnections();
    }
} finally {
    rmSync(dir, { recursive: true, force: true });
}
