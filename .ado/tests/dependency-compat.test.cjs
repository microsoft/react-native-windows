// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

const assert = require('node:assert/strict');
const fs = require('node:fs/promises');
const {createRequire} = require('node:module');
const os = require('node:os');
const path = require('node:path');
const {test} = require('node:test');
const {pathToFileURL} = require('node:url');

// Each tooling owner resolves a different supported execa release line.
for (const [owner, execaMajor, spawnMajor] of [
  ['username', 1, 6],
  ['os-locale', 4, 7],
  ['@react-native-community/cli-tools', 5, 7],
]) {
  test(`execa ${execaMajor} launches commands in a spaced path from another cwd`, async t => {
    const ownerRequire = createRequire(require.resolve(owner));
    const execaRequire = createRequire(ownerRequire.resolve('execa'));
    assert.equal(
      Number(execaRequire('./package.json').version.split('.')[0]),
      execaMajor,
    );
    assert.equal(
      Number(execaRequire('cross-spawn/package.json').version.split('.')[0]),
      spawnMajor,
    );
    const dir = await fs.mkdtemp(path.join(os.tmpdir(), 'command compat '));
    t.after(() => fs.rm(dir, {recursive: true, force: true}));
    const bin = path.join(dir, 'bin folder');
    const cwd = path.join(dir, 'other cwd');
    await fs.mkdir(bin);
    await fs.mkdir(cwd);
    await fs.writeFile(
      path.join(bin, 'args.cjs'),
      'process.stdout.write(JSON.stringify(process.argv.slice(2)));',
    );
    const windows = process.platform === 'win32';
    const command = path.join(bin, windows ? 'args.cmd' : 'args.sh');
    await fs.writeFile(
      command,
      windows
        ? `@"${process.execPath}" "%~dp0args.cjs" %*\r\n`
        : `#!/bin/sh\nexec "${process.execPath}" "$(dirname "$0")/args.cjs" "$@"\n`,
      {mode: 0o755},
    );
    const args = ['two words', 'say "hello"', 'plain'];
    const pathKey =
      (windows &&
        Object.keys(process.env).find(key => key.toUpperCase() === 'PATH')) ||
      'PATH';
    // Both lookup forms must preserve arguments and the script's own directory.
    for (const [lookup, executable] of [
      ['absolute path', command],
      ['PATH basename', path.basename(command)],
    ]) {
      await t.test(lookup, async () => {
        const result = await ownerRequire('execa')(executable, args, {
          cwd,
          env: {
            [pathKey]: `${bin}${path.delimiter}${process.env[pathKey] || ''}`,
          },
          timeout: 10000,
        });
        assert.deepEqual(JSON.parse(result.stdout), args);
      });
    }
  });
}

test('markdownlint renders Markdown and its math extension renders inline and display math', async () => {
  const markdownlintRequire = createRequire(require.resolve('markdownlint'));
  const MarkdownIt = markdownlintRequire('markdown-it');
  assert.match(new MarkdownIt().render('# Heading\n'), /<h1>Heading<\/h1>/);
  const load = name =>
    import(pathToFileURL(markdownlintRequire.resolve(name)).href);
  const {lint} = await load('markdownlint/sync');
  const result = lint({
    strings: {document: '# Heading\n\nA formula: $x^2$.\n'},
    config: {default: true},
  });
  assert.deepEqual(result.document, []);
  const {micromark} = await load('micromark');
  const {math, mathHtml} = await load('micromark-extension-math');
  const html = micromark('Inline $x^2$.\n\n$$\ny = x + 1\n$$\n', {
    extensions: [math()],
    htmlExtensions: [mathHtml()],
  });
  assert.match(html, /class="math math-inline"/);
  assert.match(html, /class="math math-display"/);
  assert.match(html, /class="katex"/);
  assert.doesNotMatch(html, /katex-error/);
});
