# @rnw-scripts/extract-zip

Private ZIP extraction workspace used by repository Puppeteer tooling through a
root Yarn resolution.

## API

The CommonJS API is `extract(zipPath, options)`, returning a promise.
`options.dir` must be an absolute destination path. Supported options include
`defaultDirMode`, `defaultFileMode`, and `onEntry(entry, zipfile)`.

The extractor supports stored and compressed files, directories, entry modes,
ordinary overwrites, and contained symbolic-link entries.

## Tests

Run `node --test .ado/tests/extract-zip.test.cjs` from the repository root.
The suite includes extraction through Puppeteer's resolved module and API
compatibility checks.
