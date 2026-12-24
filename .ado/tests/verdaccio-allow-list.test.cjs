// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

const assert = require('node:assert/strict');
const {execFileSync} = require('node:child_process');
const fs = require('node:fs');
const os = require('node:os');
const path = require('node:path');
const {test} = require('node:test');

const repoRoot = path.resolve(__dirname, '..', '..');

test('Verdaccio exempts every publishable workspace package from its age gate', t => {
  const root = fs.mkdtempSync(path.join(os.tmpdir(), 'rnw-verdaccio-allow-'));
  t.after(() => fs.rmSync(root, {recursive: true, force: true}));
  const generator = path.join(root, 'generate-config.js');
  fs.copyFileSync(
    path.join(repoRoot, '.ado', 'verdaccio', 'generate-config.js'),
    generator,
  );
  execFileSync(process.execPath, [generator]);
  const config = fs.readFileSync(path.join(root, 'config.generated.yaml'), 'utf8');
  const allow = config.match(
    /^filters:\n  '@verdaccio\/package-filter':\n    minAgeDays: 8\n    allow:\n((?:      - .+\n)+)/m,
  );
  assert.ok(allow, 'Generated config must enable the age gate and allow list');
  const entries = [...allow[1].matchAll(/- (package|scope): '?([^'\n]+)'?/g)];
  const packages = new Set(
    entries.filter(([, type]) => type === 'package').map(([, , name]) => name),
  );
  const scopes = new Set(
    entries.filter(([, type]) => type === 'scope').map(([, , name]) => name),
  );
  const manifest = JSON.parse(
    fs.readFileSync(path.join(repoRoot, 'package.json'), 'utf8'),
  );
  const publishable = [];
  // npmPack.js expands trailing /* to direct subdirectories and skips private packages.
  for (const pattern of manifest.workspaces.packages) {
    const base = path.join(repoRoot, pattern.replace(/\/\*$/, ''));
    const directories = pattern.endsWith('/*')
      ? fs
          .readdirSync(base, {withFileTypes: true})
          .filter(entry => entry.isDirectory())
          .map(entry => path.join(base, entry.name))
      : [base];
    for (const directory of directories) {
      const file = path.join(directory, 'package.json');
      if (fs.existsSync(file)) {
        const workspace = JSON.parse(fs.readFileSync(file, 'utf8'));
        if (workspace.private !== true) {
          publishable.push(workspace.name);
        }
      }
    }
  }
  assert.ok(publishable.length > 0, 'Must discover publishable workspaces');
  assert.deepEqual(
    publishable.filter(
      name =>
        !packages.has(name) &&
        !(name.startsWith('@') && scopes.has(name.split('/')[0])),
    ),
    [],
    'Every package published to Verdaccio must have a package or scope exemption',
  );
});
