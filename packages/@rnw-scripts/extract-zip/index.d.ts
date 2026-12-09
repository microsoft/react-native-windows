// Based on extract-zip 2.x; see LICENSE for the BSD-2-Clause notice.
// Original definitions by Mizunashi Mana (https://github.com/mizunashi-mana).

import {Entry, ZipFile} from 'yauzl';

declare namespace extract {
  interface Options {
    dir: string;
    defaultDirMode?: number;
    defaultFileMode?: number;
    onEntry?: (entry: Entry, zipfile: ZipFile) => void;
  }
}

declare function extract(zipPath: string, opts: extract.Options): Promise<void>;

export = extract;
