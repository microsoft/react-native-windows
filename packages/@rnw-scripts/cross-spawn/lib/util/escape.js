'use strict';

// See http://www.robvanderwoude.com/escapechars.php
// Note that % is not included because escaping it with ^ doesn't prevent %VAR% expansion if
// a variable named `VAR^` exists, see `escapePercent()` below
const metaCharsRegExp = /([()\][!^"`<>&|;, *?])/g;

// cmd.exe treats CR and LF as command separators and there's no way to escape them
// Allowing them would enable command injection, so we reject them instead
const lineBreakRegExp = /[\r\n]/;

function assertNoLineBreaks(arg) {
    if (lineBreakRegExp.test(arg)) {
        throw new TypeError('The command and its arguments cannot contain line breaks when executed through cmd.exe');
    }
}

// %VAR% is expanded even inside double quotes or when escaped with ^, so we replace % with %%cd:~,%
// The latter is an empty substring of the %cd% dynamic variable, which interrupts the expansion
// This must be done after escaping meta chars, as the replacement must not be escaped itself
function escapePercent(arg) {
    return arg.replace(/%/g, '%%cd:~,%');
}

// Quotes an argument so that it's parsed back verbatim by programs following the Microsoft C runtime rules,
// where backslashes are only special when they precede a double quote
// Algorithm below is based on https://qntm.org/cmd, but implemented with a loop instead of regular expressions,
// which runs in linear time and correctly handles any number of backslashes
function quoteArgument(arg, escapedQuote) {
    let quoted = '"';
    let backslashes = 0;

    for (const char of arg) {
        if (char === '\\') {
            backslashes += 1;
            continue;
        }

        if (char === '"') {
            // Sequence of backslashes followed by a double quote:
            // double up all the backslashes and escape the double quote
            quoted += '\\'.repeat(backslashes * 2) + escapedQuote;
        } else {
            // All other backslashes occur literally
            quoted += '\\'.repeat(backslashes) + char;
        }

        backslashes = 0;
    }

    // Sequence of backslashes followed by the end of the string (which will become a double quote):
    // double up all the backslashes
    return `${quoted}${'\\'.repeat(backslashes * 2)}"`;
}

function escapeCommand(arg) {
    assertNoLineBreaks(arg);

    // Quote the command, so that cmd.exe treats it as a single name
    // Otherwise cmd.exe would end the name at the first space, tab, `,`, `;` or `=`, even if escaped with ^,
    // and run whatever it finds with that name, e.g. a batch file, with the rest as extra arguments
    // Command names can't contain double quotes, see `parse.js`, and meta chars are literal inside quotes
    return `"${escapePercent(arg)}"`;
}

function escapeArgument(arg) {
    // Convert to string
    arg = `${arg}`;

    assertNoLineBreaks(arg);

    // Quote the whole thing, escaping double quotes with a backslash
    arg = quoteArgument(arg, '\\"');

    // Escape meta chars and neutralize %VAR% expansion
    arg = escapePercent(arg.replace(metaCharsRegExp, '^$1'));

    return arg;
}

// Batch files (.bat and .cmd) usually proxy their arguments with %* or read them with "%~1",
// which makes cmd.exe parse them a second time, after ^ escapes have already been consumed
// Instead of escaping meta chars with ^, we rely on double quotes, which keep meta chars literal in both parses
// This is the same approach taken by Rust after BatBadBut (CVE-2024-24576)

function escapeBatchCommand(arg) {
    assertNoLineBreaks(arg);

    // Command names can't contain double quotes, so we just need to quote it
    return `"${escapePercent(arg)}"`;
}

function escapeBatchArgument(arg) {
    // Convert to string
    arg = `${arg}`;

    assertNoLineBreaks(arg);

    // Quote the whole thing, escaping double quotes by doubling them, which keeps cmd.exe's quoting balanced
    return escapePercent(quoteArgument(arg, '""'));
}

module.exports.command = escapeCommand;
module.exports.argument = escapeArgument;
module.exports.batchCommand = escapeBatchCommand;
module.exports.batchArgument = escapeBatchArgument;
