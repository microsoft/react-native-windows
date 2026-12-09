/**
 * Copyright (c) Microsoft Corporation.
 * Licensed under the MIT License.
 * @format
 * @ts-check
 */

const glob = require('glob');
const path = require('path');
const {cleanTask, copyTask, series} = require('just-scripts');

const rnDir = path.dirname(require.resolve('react-native/package.json'));
// The Jest setup, mocks, and related helpers moved out of the react-native
// package and into @react-native/jest-preset in newer React Native versions.
const jestPresetDir = path.dirname(
  require.resolve('@react-native/jest-preset/package.json'),
);
const rnCopiesDir = path.join(
  path.dirname(require.resolve('react-native-windows/package.json')),
  'ReactCopies',
);

exports.copyTask = baseDir => {
  const reactNative = (...files) => files.map(f => path.join(rnDir, f));
  const jestPreset = (...files) => files.map(f => path.join(jestPresetDir, f));
  const reactCopies = (...files) => files.map(f => path.join(rnCopiesDir, f));
  const src = (...files) => files.map(f => path.join(baseDir, 'src-win', f));
  const base = file => path.join(baseDir, file);

  return series(
    exports.cleanTask(baseDir),

    copyTask({
      paths: reactNative('flow/**'),
      dest: base('flow'),
    }),
    copyTask({
      paths: jestPreset('jest/**'),
      dest: base('jest'),
    }),
    copyTask({
      paths: reactCopies('IntegrationTests/**'),
      dest: base('IntegrationTests'),
    }),
    copyTask({
      paths: reactNative(
        'Libraries/**/*.+(d.ts|js|jsx|png|gif|jpg|html|js.flow)',
      ),
      dest: base('Libraries'),
    }),
    copyTask({
      paths: reactNative('src/**/*.+(d.ts|js|jsx|png|gif|jpg|html)'),
      dest: base('src'),
    }),
    copyTask({
      paths: reactNative(
        'src/private/webapis/performance/UserTimingExtensibility.js.flow',
      ),
      dest: base('src/private/webapis/performance'),
      rename: 'UserTimingExtensibility.js', // Rename .js.flow to .js
    }),
    copyTask({
      paths: reactNative('index.js', 'interface.js', 'rn-get-polyfills.js'),
      dest: base('.'),
    }),

    copyTask({paths: src('**/*+(.d.ts|.js|.png|.flow)'), dest: base('.')}),
  );
};

exports.cleanTask = baseDir => {
  const base = file => path.join(baseDir, file);

  return cleanTask({
    paths: [
      base('flow'),
      base('jest'),

      // IntegrationTests overlaps with the desktop test runner, so we need to
      // be careful about what is removed until that is fixed.
      ...glob.sync('IntegrationTests/**/*.+(js|command|png)', {
        cwd: baseDir,
        absolute: true,
      }),

      base('Libraries'),
      base('src'),
      base('index.js'),
      base('interface.js'),
      base('rn-get-polyfills.js'),
      base('src-win/rntypes'),
      base('types'),
      base('types_generated'),

      // Remove TS compiled gunk in our root
      ...glob.sync(
        '+(index|typings-index)*(.windows|.win32)*(.d)+(.js|.ts)*(.map)',
        {
          cwd: baseDir,
          absolute: true,
        },
      ),
    ],
  });
};
