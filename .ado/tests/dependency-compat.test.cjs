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

test('depcheck parses source files, ignores patterns, and recognizes gulp plugins', async t => {
  const dir = await fs.mkdtemp(path.join(os.tmpdir(), 'depcheck-compat-'));
  t.after(() => fs.rm(dir, {recursive: true, force: true}));
  await fs.writeFile(path.join(dir, 'index.js'), "require('used-package');");
  await fs.mkdir(path.join(dir, 'ignored'));
  await fs.writeFile(path.join(dir, 'ignored/file.js'), "require('ignored-package');");
  await fs.writeFile(
    path.join(dir, 'gulpfile.js'),
    "const plugins = require('gulp-load-plugins')(); plugins.compile();",
  );
  // Both the workspace and published just-task copy must resolve the adaptation.
  for (const owner of ['@rnw-scripts/just-task', '@react-native-windows/find-dotnet-tools']) {
    const ownerRequire = createRequire(require.resolve(`${owner}/package.json`));
    const scriptsRequire = owner === '@rnw-scripts/just-task'
      ? ownerRequire
      : createRequire(ownerRequire.resolve('@rnw-scripts/just-task'));
    const depcheck = scriptsRequire('depcheck');
    const result = await depcheck(dir, {
      package: {
        dependencies: {
          'used-package': '*',
          'gulp-load-plugins': '*',
          'gulp-compile': '*',
          'unused-package': '*',
        },
      },
      ignorePatterns: ['ignored/**'],
      ignoreMatches: ['unused-*'],
      parsers: {'**/*.js': depcheck.parser.es6},
      detectors: [depcheck.detector.requireCallExpression],
      specials: [depcheck.special['gulp-load-plugins']],
    });
    assert.deepEqual(result.invalidFiles, {});
    assert.deepEqual(result.invalidDirs, {});
    assert.deepEqual(result.missing, {});
    assert.deepEqual(result.dependencies, []);
    assert.deepEqual(Object.keys(result.using).sort(), [
      'gulp-compile', 'gulp-load-plugins', 'used-package',
    ]);
  }
});

test('matcher consumers preserve globstar, brace, dotfile, and exclusion patterns', () => {
  // These patterns exercise the matching options used by the lint/build consumers.
  const cases = [
    ['src/nested/file.ts', '**/*.{ts,tsx}', {}, true],
    ['src/file.js', '**/*.{ts,tsx}', {}, false],
    ['.eslintrc.js', '**/*.js', {dot: true}, true],
    ['.eslintrc.js', '**/*.js', {}, false],
    ['src/file.test.ts', '**/!(*.test).ts', {}, false],
    ['src/file.ts', '**/!(*.test).ts', {}, true],
    ['src/FOO.ts', '**/foo.ts', {nocase: true}, true],
    ['node_modules/pkg/file.ts', '**/node_modules/**', {dot: true}, true],
  ];
  const resolved = [
    'depcheck',
    '@typescript-eslint/typescript-estree',
    '@microsoft/api-extractor',
    'react-native-platform-override',
  ].map(owner => {
    const ownerRequire = createRequire(require.resolve(`${owner}/package.json`));
    return ownerRequire.resolve('minimatch');
  });
  assert.equal(new Set(resolved).size, 1);
  const {minimatch, Minimatch} = require(resolved[0]);
  for (const [file, pattern, options, expected] of cases) {
    assert.equal(minimatch(file, pattern, options), expected, `${file} ${pattern}`);
    assert.equal(new Minimatch(pattern, options).match(file), expected, `Minimatch ${pattern}`);
  }
});
