// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

const assert = require('node:assert/strict');
const fs = require('node:fs');
const {createRequire} = require('node:module');
const os = require('node:os');
const path = require('node:path');
const {Writable} = require('node:stream');
const {test} = require('node:test');
const {copyTask} = require('just-scripts');

const fsExtra = createRequire(require.resolve('just-scripts'))('fs-extra');

function runCopy(t, destination) {
  const root = fs.mkdtempSync(path.join(os.tmpdir(), 'rnw-copy-task-'));
  t.after(() => fs.rmSync(root, {recursive: true, force: true}));
  t.after(() => destination.destroy());
  const source = path.join(root, 'NativeModule.js');
  fs.writeFileSync(source, 'export interface Spec extends TurboModule {}');
  t.mock.method(fsExtra, 'createWriteStream', () => destination);

  return new Promise((resolve, reject) => {
    copyTask({paths: [source], dest: path.join(root, 'output')})(error =>
      error ? reject(error) : resolve(),
    );
  });
}

test('copy tasks wait for destination writes before codegen can read them', async t => {
  const destination = new Writable({
    write(_chunk, _encoding, callback) {
      callback();
    },
    final(callback) {
      setTimeout(callback, 25);
    },
  });

  await runCopy(t, destination);
  assert.equal(destination.writableFinished, true);
});

test('copy tasks propagate destination write failures', async t => {
  const destination = new Writable({
    write(_chunk, _encoding, callback) {
      callback();
    },
    final(callback) {
      setImmediate(() => callback(new Error('Destination write failed')));
    },
  });
  destination.on('error', () => {});

  await assert.rejects(runCopy(t, destination), /Destination write failed/);
});
