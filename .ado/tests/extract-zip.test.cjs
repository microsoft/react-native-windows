// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

const assert = require('node:assert/strict');
const {promises: fs} = require('node:fs');
const http = require('node:http');
const {createRequire} = require('node:module');
const os = require('node:os');
const path = require('node:path');
const {test} = require('node:test');
const {deflateRawSync} = require('node:zlib');
const extract = require('extract-zip');

function crc32(data) {
  let crc = 0xffffffff;
  for (const byte of data) {
    crc ^= byte;
    for (let bit = 0; bit < 8; bit++) {
      crc = (crc >>> 1) ^ (crc & 1 ? 0xedb88320 : 0);
    }
  }
  return (crc ^ 0xffffffff) >>> 0;
}

// Generate small ZIPs in memory, including duplicate names and Unix symlinks.
function zip(entries) {
  const files = [];
  const directory = [];
  let offset = 0;
  for (const {name, text = '', mode = 0o100644, compress = false} of entries) {
    const filename = Buffer.from(name);
    const data = Buffer.from(text);
    const contents = compress ? deflateRawSync(data) : data;
    const local = Buffer.alloc(30);
    local.writeUInt32LE(0x04034b50);
    local.writeUInt16LE(20, 4);
    local.writeUInt16LE(compress ? 8 : 0, 8);
    local.writeUInt32LE(crc32(data), 14);
    local.writeUInt32LE(contents.length, 18);
    local.writeUInt32LE(data.length, 22);
    local.writeUInt16LE(filename.length, 26);
    files.push(local, filename, contents);

    const central = Buffer.alloc(46);
    central.writeUInt32LE(0x02014b50);
    central.writeUInt16LE((3 << 8) | 20, 4);
    central.writeUInt16LE(20, 6);
    central.writeUInt16LE(compress ? 8 : 0, 10);
    central.writeUInt32LE(crc32(data), 16);
    central.writeUInt32LE(contents.length, 20);
    central.writeUInt32LE(data.length, 24);
    central.writeUInt16LE(filename.length, 28);
    central.writeUInt32LE((mode << 16) >>> 0, 38);
    central.writeUInt32LE(offset, 42);
    directory.push(central, filename);
    offset += local.length + filename.length + contents.length;
  }
  const central = Buffer.concat(directory);
  const end = Buffer.alloc(22);
  end.writeUInt32LE(0x06054b50);
  end.writeUInt16LE(entries.length, 8);
  end.writeUInt16LE(entries.length, 10);
  end.writeUInt32LE(central.length, 12);
  end.writeUInt32LE(offset, 16);
  return Buffer.concat([...files, central, end]);
}

async function fixture(t, entries) {
  const root = await fs.mkdtemp(path.join(os.tmpdir(), 'rnw-extract-zip-'));
  t.after(() => fs.rm(root, {recursive: true, force: true}));
  const dir = path.join(await fs.realpath(root), 'destination');
  const archive = path.join(root, 'archive.zip');
  await fs.mkdir(dir);
  await fs.writeFile(archive, zip(entries));
  return {root, dir, archive};
}

async function symlink(t, target, link, type = 'file') {
  try {
    await fs.symlink(target, link, type);
    return true;
  } catch (error) {
    if (process.platform !== 'win32' || error.code !== 'EPERM') {
      throw error;
    }
    t.skip('Windows runner does not grant symbolic-link creation privileges');
    return false;
  }
}

test('extracts stored/deflated files, directories, and invokes onEntry', async t => {
  const entries = [
    {name: 'folder/', mode: 0o40755},
    {name: 'folder/plain.txt', text: 'plain'},
    {name: 'nested/compressed.txt', text: 'compressed'.repeat(100), compress: true},
  ];
  const {dir, archive} = await fixture(t, entries);
  const visited = [];
  await extract(archive, {
    dir,
    onEntry: entry => visited.push(entry.fileName),
  });
  assert.deepEqual(visited, entries.map(entry => entry.name));
  assert.equal(await fs.readFile(path.join(dir, 'folder/plain.txt'), 'utf8'), 'plain');
  assert.equal(
    await fs.readFile(path.join(dir, 'nested/compressed.txt'), 'utf8'),
    'compressed'.repeat(100),
  );
});

test('preserves overwrites of regular files and duplicate regular entries', async t => {
  const {dir, archive} = await fixture(t, [
    {name: 'file.txt', text: 'first'},
    {name: 'file.txt', text: 'last'},
  ]);
  await fs.writeFile(path.join(dir, 'file.txt'), 'original');
  await extract(archive, {dir});
  assert.equal(await fs.readFile(path.join(dir, 'file.txt'), 'utf8'), 'last');
});

test('rejects a symbolic-link leaf before writing on every platform', async t => {
  const {dir, archive} = await fixture(t, [{name: 'file.txt', text: 'replacement'}]);
  const destination = path.join(dir, 'file.txt');
  await fs.writeFile(destination, 'original');
  const lstat = fs.lstat.bind(fs);
  t.mock.method(fs, 'lstat', async (...args) =>
    args[0] === destination ? {isSymbolicLink: () => true} : lstat(...args),
  );
  await assert.rejects(extract(archive, {dir}), /Refusing to overwrite symbolic link/);
  assert.equal(await fs.readFile(destination, 'utf8'), 'original');
});

test('does not swallow lstat errors other than ENOENT', async t => {
  const {dir, archive} = await fixture(t, [{name: 'file.txt', text: 'replacement'}]);
  const destination = path.join(dir, 'file.txt');
  const error = Object.assign(new Error('permission denied'), {code: 'EACCES'});
  const lstat = fs.lstat.bind(fs);
  t.mock.method(fs, 'lstat', async (...args) => {
    if (args[0] === destination) {
      throw error;
    }
    return lstat(...args);
  });
  await assert.rejects(extract(archive, {dir}), value => value === error);
  await assert.rejects(fs.stat(destination), {code: 'ENOENT'});
});

test('rejects a pre-existing symlink to a file outside the destination', async t => {
  const {root, dir, archive} = await fixture(t, [{name: 'link', text: 'replacement'}]);
  const target = path.join(root, 'canary.txt');
  await fs.writeFile(target, 'original');
  if (!(await symlink(t, target, path.join(dir, 'link')))) {
    return;
  }
  await assert.rejects(extract(archive, {dir}), /Refusing to overwrite symbolic link/);
  assert.equal(await fs.readFile(target, 'utf8'), 'original');
});

test('rejects a dangling symlink without creating its outside target', async t => {
  const {root, dir, archive} = await fixture(t, [{name: 'link', text: 'replacement'}]);
  const target = path.join(root, 'missing.txt');
  if (!(await symlink(t, target, path.join(dir, 'link')))) {
    return;
  }
  await assert.rejects(extract(archive, {dir}), /Refusing to overwrite symbolic link/);
  await assert.rejects(fs.stat(target), {code: 'ENOENT'});
});

test('rejects a symlink archive entry followed by a same-named regular file', async t => {
  const {root, dir, archive} = await fixture(t, [
    {name: 'link', text: 'canary.txt', mode: 0o120777},
    {name: 'link', text: 'replacement'},
  ]);
  const target = path.join(dir, 'canary.txt');
  await fs.writeFile(target, 'original');
  const probe = path.join(root, 'symlink-probe');
  if (!(await symlink(t, target, probe))) {
    return;
  }
  await fs.unlink(probe);
  await assert.rejects(extract(archive, {dir}), /Refusing to overwrite symbolic link/);
  assert.equal(await fs.readFile(target, 'utf8'), 'original');
  assert.equal((await fs.lstat(path.join(dir, 'link'))).isSymbolicLink(), true);
});

test('preserves legitimate symbolic-link archive entries', async t => {
  const {root, dir, archive} = await fixture(t, [
    {name: 'file.txt', text: 'original'},
    {name: 'link', text: 'file.txt', mode: 0o120777},
  ]);
  const probe = path.join(root, 'symlink-probe');
  if (!(await symlink(t, archive, probe))) {
    return;
  }
  await fs.unlink(probe);
  await extract(archive, {dir});
  assert.equal((await fs.lstat(path.join(dir, 'link'))).isSymbolicLink(), true);
  assert.equal(await fs.readFile(path.join(dir, 'link'), 'utf8'), 'original');
});

test('does not follow a symlink leaf even when its target is inside the destination', async t => {
  const {dir, archive} = await fixture(t, [{name: 'link', text: 'replacement'}]);
  const target = path.join(dir, 'file.txt');
  await fs.writeFile(target, 'original');
  if (!(await symlink(t, target, path.join(dir, 'link')))) {
    return;
  }
  await assert.rejects(extract(archive, {dir}), /Refusing to overwrite symbolic link/);
  assert.equal(await fs.readFile(target, 'utf8'), 'original');
});

test('extracts files through the replacement resolved by Puppeteer', async t => {
  const automation = createRequire(
    require.resolve('@react-native-windows/automation/package.json'),
  );
  const webdriver = createRequire(automation.resolve('webdriverio/package.json'));
  const puppeteer = createRequire(webdriver.resolve('puppeteer-core/package.json'));
  assert.equal(puppeteer('extract-zip/package.json').name, '@rnw-scripts/extract-zip');
  const {dir, archive} = await fixture(t, [
    {name: 'file.txt', text: 'consumer bytes'},
  ]);
  await puppeteer('extract-zip')(archive, {dir});
  assert.equal(await fs.readFile(path.join(dir, 'file.txt'), 'utf8'), 'consumer bytes');
});

test('Puppeteer BrowserFetcher downloads and installs a ZIP archive', {timeout: 15000}, async t => {
  t.mock.property(process, 'env', {...process.env, NO_PROXY: '127.0.0.1,localhost'});
  const {root} = await fixture(t, []);
  const archive = zip([{name: 'chrome-win/chrome.exe', text: 'browser bytes'}]);
  const requests = [];
  const server = http.createServer((request, response) => {
    requests.push(request.url);
    response.writeHead(200, {'Content-Length': archive.length});
    response.end(archive);
  });
  t.after(() => new Promise(resolve => server.close(resolve)));
  await new Promise(resolve => server.listen(0, '127.0.0.1', resolve));
  const host = `http://127.0.0.1:${server.address().port}`;
  const automation = createRequire(require.resolve('@react-native-windows/automation/package.json'));
  const webdriver = createRequire(automation.resolve('webdriverio/package.json'));
  const {BrowserFetcher} = webdriver('puppeteer-core/lib/cjs/puppeteer/node/BrowserFetcher.js');
  const fetcher = new BrowserFetcher(root, {
    path: path.join(root, 'downloads'), host, platform: 'win64',
  });
  const revision = await fetcher.download('800000');
  assert.equal(revision.local, true);
  assert.equal(await fs.readFile(revision.executablePath, 'utf8'), 'browser bytes');
  assert.deepEqual(requests, ['/chromium-browser-snapshots/Win_x64/800000/chrome-win.zip']);
  assert.deepEqual(await fs.readdir(path.join(root, 'downloads')), ['win64-800000']);
});

test('rejects escaping symlink targets before creating directories or links', async t => {
  // Both existing and dangling outside targets must be rejected before mutation.
  for (const target of ['../canary.txt', '../../canary.txt', '../../missing/target.txt']) {
    await t.test(target, async t => {
      const {root, dir, archive} = await fixture(t, [
        {name: target === '../canary.txt' ? 'link' : 'uncreated/link', text: target, mode: 0o120777},
      ]);
      const canary = path.join(root, 'canary.txt');
      await fs.writeFile(canary, 'original');
      await assert.rejects(extract(archive, {dir}), /Out of bound path/);
      assert.deepEqual(await fs.readdir(dir), []);
      assert.equal(await fs.readFile(canary, 'utf8'), 'original');
      await assert.rejects(fs.lstat(path.join(root, 'missing')), {code: 'ENOENT'});
    });
  }
});

test('rejects traversal and absolute entry paths without creating output', async t => {
  // Cover native absolute paths and Windows drive/UNC spellings on every host.
  for (const kind of ['traversal', 'absolute', 'drive', 'drive-relative', 'UNC']) {
    await t.test(kind, async t => {
      const {root, dir, archive} = await fixture(t, []);
      const names = {
        traversal: '../outside/file',
        absolute: path.join(root, 'outside/file'),
        drive: 'C:/outside/file',
        'drive-relative': 'C:outside',
        UNC: '\\\\server\\share\\file',
      };
      await fs.writeFile(archive, zip([{name: names[kind], text: 'unexpected'}]));
      await assert.rejects(extract(archive, {dir}), /absolute path|invalid relative path/);
      assert.deepEqual(await fs.readdir(dir), []);
      assert.deepEqual((await fs.readdir(root)).sort(), ['archive.zip', 'destination']);
    });
  }
});

test('rejects extraction through an outside parent symlink before mkdir', async t => {
  // File, directory, and dangling-parent cases must all be checked before mkdir.
  for (const name of ['bridge/new/file.txt', 'bridge/new/', 'dangling/new/file.txt']) {
    await t.test(name, async t => {
      const {root, dir, archive} = await fixture(t, [{name, text: 'unexpected'}]);
      const outside = path.join(root, 'outside');
      await fs.mkdir(outside);
      const dangling = name.startsWith('dangling');
      const target = dangling ? path.join(outside, 'missing') : outside;
      const link = path.join(dir, dangling ? 'dangling' : 'bridge');
      if (!(await symlink(t, target, link, 'dir'))) {
        return;
      }
      await assert.rejects(extract(archive, {dir}), /Out of bound path/);
      assert.deepEqual(await fs.readdir(outside), []);
    });
  }
});

test('validates paths changed by onEntry before creating output', async t => {
  const {root, dir, archive} = await fixture(t, [{name: 'file.txt', text: 'unexpected'}]);
  await assert.rejects(
    extract(archive, {
      dir,
      onEntry: entry => {
        entry.fileName = '../outside/file';
      },
    }),
    /invalid relative path/,
  );
  assert.deepEqual(await fs.readdir(dir), []);
  await assert.rejects(fs.lstat(path.join(root, 'outside')), {code: 'ENOENT'});
});

test('rejects dangling targets reached through an outside symlink', async t => {
  const {root, dir, archive} = await fixture(t, [
    {name: 'new/link', text: '../bridge/missing/target', mode: 0o120777},
  ]);
  const outside = path.join(root, 'outside');
  await fs.mkdir(outside);
  if (!(await symlink(t, outside, path.join(dir, 'bridge'), 'dir'))) {
    return;
  }
  await assert.rejects(extract(archive, {dir}), /Out of bound path/);
  await assert.rejects(fs.lstat(path.join(dir, 'new')), {code: 'ENOENT'});
  assert.deepEqual(await fs.readdir(outside), []);
});

test('rejects parent segments after a missing symlink-target component', async t => {
  const {root, dir, archive} = await fixture(t, [
    {name: 'a', text: 'b/..', mode: 0o120777},
    {name: 'b', text: '.', mode: 0o120777},
  ]);
  await assert.rejects(extract(archive, {dir}), /Ambiguous path/);
  assert.deepEqual(await fs.readdir(dir), []);
  assert.deepEqual((await fs.readdir(root)).sort(), ['archive.zip', 'destination']);
});

test('rejects parent segments after a symlink-target alias', async t => {
  const {root, dir, archive} = await fixture(t, [
    {name: 's/t/', mode: 0o40755},
    {name: 's/r/', mode: 0o40755},
    {name: 'r/', mode: 0o40755},
    {name: 'q', text: 's/t', mode: 0o120777},
    {name: 'p', text: 'q/../r', mode: 0o120777},
    {name: 'p/L', text: '../..', mode: 0o120777},
    {name: 'p/L/evil', text: 'unexpected'},
  ]);
  const probe = path.join(root, 'symlink-probe');
  if (!(await symlink(t, dir, probe, 'dir'))) {
    return;
  }
  await fs.unlink(probe);
  await assert.rejects(extract(archive, {dir}), /Ambiguous path/);
  await assert.rejects(fs.lstat(path.join(dir, 'p')), {code: 'ENOENT'});
  assert.equal(await fs.readlink(path.join(dir, 'q')), path.join('s', 't'));
  assert.deepEqual((await fs.readdir(dir)).sort(), ['q', 'r', 's']);
  assert.deepEqual(await fs.readdir(path.join(dir, 'r')), []);
  assert.deepEqual(await fs.readdir(path.join(dir, 's/r')), []);
  assert.deepEqual(await fs.readdir(path.join(dir, 's/t')), []);
  assert.deepEqual((await fs.readdir(root)).sort(), ['archive.zip', 'destination']);
});

test('rejects parent segments in existing symlink targets before mutation', async t => {
  // Both parent traversal and symlink-target validation must inspect readlink results.
  for (const entry of [
    {name: 'bridge/file.txt', text: 'unexpected'},
    {name: 'new/link', text: '../bridge/target', mode: 0o120777},
  ]) {
    await t.test(entry.name, async t => {
      const {root, dir, archive} = await fixture(t, [entry]);
      if (!(await symlink(t, 'missing/..', path.join(dir, 'bridge'), 'dir'))) {
        return;
      }
      await assert.rejects(extract(archive, {dir}), /Ambiguous path/);
      assert.deepEqual(await fs.readdir(dir), ['bridge']);
      assert.deepEqual((await fs.readdir(root)).sort(), ['archive.zip', 'destination']);
    });
  }
});

test('rejects parent segments after an outside symlink in a target', async t => {
  const {root, dir, archive} = await fixture(t, [
    {name: 'link', text: 'bridge/../missing', mode: 0o120777},
  ]);
  const outside = path.join(root, 'outside', 'nested');
  await fs.mkdir(outside, {recursive: true});
  if (!(await symlink(t, outside, path.join(dir, 'bridge'), 'dir'))) {
    return;
  }
  await assert.rejects(extract(archive, {dir}), /Ambiguous path/);
  await assert.rejects(fs.lstat(path.join(dir, 'link')), {code: 'ENOENT'});
  assert.deepEqual(await fs.readdir(outside), []);
});

test('preserves contained dangling symlinks with parent-relative targets', async t => {
  const {root, dir, archive} = await fixture(t, [
    {name: 'nested/link', text: '../missing.txt', mode: 0o120777},
  ]);
  const probe = path.join(root, 'symlink-probe');
  if (!(await symlink(t, archive, probe))) {
    return;
  }
  await fs.unlink(probe);
  await extract(archive, {dir});
  assert.equal((await fs.lstat(path.join(dir, 'nested/link'))).isSymbolicLink(), true);
  await fs.writeFile(path.join(dir, 'missing.txt'), 'contained');
  assert.equal(await fs.readFile(path.join(dir, 'nested/link'), 'utf8'), 'contained');
});

test('preserves entry modes and default modes where supported', async t => {
  const {dir, archive} = await fixture(t, [
    {name: 'folder/', mode: 0},
    {name: 'folder/default.txt', text: 'default', mode: 0},
    {name: 'executable', text: 'executable', mode: 0o100755},
  ]);
  await extract(archive, {dir, defaultDirMode: 0o700, defaultFileMode: 0o600});
  assert.equal(await fs.readFile(path.join(dir, 'folder/default.txt'), 'utf8'), 'default');
  // Windows does not implement POSIX execute bits or directory permissions.
  if (process.platform !== 'win32') {
    assert.equal((await fs.stat(path.join(dir, 'folder'))).mode & 0o777, 0o700);
    assert.equal((await fs.stat(path.join(dir, 'folder/default.txt'))).mode & 0o777, 0o600);
    assert.equal((await fs.stat(path.join(dir, 'executable'))).mode & 0o777, 0o755 & ~process.umask());
  }
});
