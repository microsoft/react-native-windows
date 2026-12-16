# @rnw-scripts/extract-zip

This private workspace provides ZIP extraction for `puppeteer-core` 5.5 and
`@electron/packager` 18.4 through a root Yarn resolution.

## API compatibility

The CommonJS API is `extract(zipPath, options)`, returning a promise.
`options.dir` must be an absolute destination path. The API preserves file and
directory extraction, ordinary overwrites, entry modes, `defaultDirMode`,
`defaultFileMode`, `onEntry(entry, zipfile)`, and contained symbolic-link entries.

## Tests

Root `yarn test` runs
[`.ado/tests/extract-zip.test.cjs`](../../../.ado/tests/extract-zip.test.cjs),
including extraction through Puppeteer and Electron Packager, API compatibility,
and path validation.

On Windows, real symbolic-link cases run with Developer Mode or symbolic-link
privileges and are skipped otherwise. Mocked leaf and error checks run on every
platform.
