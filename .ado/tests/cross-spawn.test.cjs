// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

const assert = require('node:assert/strict');
const fs = require('node:fs');
const {createRequire} = require('node:module');
const os = require('node:os');
const path = require('node:path');
const {test} = require('node:test');

const rootRequire = createRequire(path.resolve(__dirname, '../../package.json'));
const workspace = fs.realpathSync(
  path.resolve(__dirname, '../../packages/@rnw-scripts/cross-spawn'),
);
const consumers = [
  ['execa 1', createRequire(rootRequire.resolve('username'))],
  ['execa 5', createRequire(rootRequire.resolve('jest-changed-files'))],
];

test('tooling consumers resolve the private cross-spawn workspace', () => {
  const requires = consumers.map(([name, parent]) => {
    const requireExeca = createRequire(parent.resolve('execa'));
    assert.equal(
      requireExeca('./package.json').version,
      name === 'execa 1' ? '1.0.0' : '5.1.1',
    );
    return requireExeca;
  });
  requires.push(createRequire(rootRequire.resolve('eslint')));
  for (const consumerRequire of requires) {
    assert.equal(
      fs.realpathSync(consumerRequire.resolve('cross-spawn')),
      path.join(workspace, 'index.js'),
    );
    assert.equal(
      fs.realpathSync(consumerRequire.resolve('cross-spawn/package.json')),
      path.join(workspace, 'package.json'),
    );
    const manifest = consumerRequire('cross-spawn/package.json');
    assert.equal(manifest.name, '@rnw-scripts/cross-spawn');
    assert.equal(manifest.version, '0.0.0');
    const spawn = consumerRequire('cross-spawn');
    assert.equal(spawn, spawn.spawn);
    for (const key of ['sync', '_parse', '_enoent']) {
      assert.ok(spawn[key]);
    }
  }
});

for (const [name, parent] of consumers) {
  const execa = parent('execa');
  test(`${name} executes Node asynchronously and synchronously and propagates failures`, async () => {
    const args = ['-e', 'console.log(JSON.stringify(process.argv.slice(1)))', 'a b'];
    assert.equal((await execa(process.execPath, args)).stdout, '["a b"]');
    assert.equal(execa.sync(process.execPath, args).stdout, '["a b"]');
    const failure = name === 'execa 1' ? {code: 23} : {exitCode: 23};
    await assert.rejects(
      execa(process.execPath, ['-e', 'process.exit(23)']),
      failure,
    );
    assert.throws(
      () => execa.sync(process.execPath, ['-e', 'process.exit(23)']),
      failure,
    );
    const missing = path.join(os.tmpdir(), 'rnw-command-does-not-exist', 'absent');
    const missingFailure =
      name === 'execa 5' && process.platform === 'win32'
        ? error => {
            assert.equal(error.failed, true);
            assert.ok(Number.isInteger(error.exitCode));
            assert.notEqual(error.exitCode, 0);
            return true;
          }
        : {code: 'ENOENT'};
    await assert.rejects(execa(missing), missingFailure);
    assert.throws(
      () => execa.sync(missing),
      name === 'execa 1' ? {failed: true} : missingFailure,
    );
  });

  test(
    `${name} preserves batch arguments and rejects line breaks without command injection`,
    {skip: process.platform !== 'win32', timeout: 30000},
    async t => {
      const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'rnw-cross-spawn-'));
      t.after(() => fs.rmSync(dir, {recursive: true, force: true}));
      const batch = path.join(dir, 'forward.bat');
      fs.writeFileSync(
        path.join(dir, 'argv.js'),
        'console.log(JSON.stringify(process.argv.slice(2)))',
      );
      fs.writeFileSync(
        batch,
        `@"${process.execPath}" "%~dp0argv.js" %*\r\n`,
      );
      // Adapted from cross-spawn v7.1.2's MIT-licensed batch escaping tests.
      // Each argument probes a distinct cmd.exe expansion or quoting boundary.
      const args = [
        'hello world',
        '',
        '&',
        '%PATH%',
        '^',
        '"',
        'C:\\dir\\',
        'x\\\\" --evil',
        '" & echo injected>sentinel & "',
        '\\" & echo injected>sentinel & \\"',
        'a"b & echo injected>sentinel',
        '"|echo injected>sentinel',
      ];
      const options = {cwd: dir, timeout: 10000};
      assert.deepEqual(
        JSON.parse((await execa(batch, args, options)).stdout),
        args,
      );
      assert.deepEqual(JSON.parse(execa.sync(batch, args, options).stdout), args);
      for (const lineBreak of ['\r', '\n']) {
        const payload = [`foo${lineBreak}echo injected>sentinel`];
        await assert.rejects(async () => execa(batch, payload, options), TypeError);
        assert.throws(() => execa.sync(batch, payload, options), TypeError);
      }
      assert.equal(fs.existsSync(path.join(dir, 'sentinel')), false);
    },
  );
}
