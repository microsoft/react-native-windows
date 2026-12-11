# @rnw-scripts/cross-spawn

Private copy of [cross-spawn](https://github.com/moxystudio/node-cross-spawn),
tag `v7.1.2`, commit `9bfd202a902078177b7e80d5eed4514ee6efc2d0`, under
the MIT license. Runtime files and LICENSE are unmodified upstream bytes.

The patched source is vendored because a fixed release is not yet available
from the approved package feed. A root Yarn resolution redirects all repository
`cross-spawn` dependencies here, including legacy 6.x consumers. This
repository-only resolution does not reach consumers of published packages.

The CommonJS API exports `spawn`, `sync`, `_parse`, and `_enoent`, with `spawn`
also the default export. Root `yarn test` exercises consumer resolution,
execa compatibility, and Windows batch argument escaping.

Replace this workspace with registry `cross-spawn` >=7.1.0 once the approved
feed and age gate permit it. Legacy 6.x consumers require a compatible patched
6.x release or a separately validated consumer upgrade.
