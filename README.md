# Melody Editor

`MelodyEditor` is a one-time data entry tool for building MIDI Clip in [LMMS](https://github.com/LMMS/lmms/) using text version of your notations.

This plugin is stable in [many aspects](references/HISTORY.md).
But some parsers may be developing. Yet, they are functional to huge extent.

## How To Compile?

[Compile MelodyEditor](references/LMMS.md) along with LMMS, like other regular plugins.
Unfortunately, it is NOT the official plugin yet.
Once compiled, you can open it from Tools > Melody Editor.

## How to get a help?

- For support, please ask or tag: [@anytizer](https://github.com/anytizer/melody-editor-so.lmms/issues) or associated volunteers.
- Also, your ideas to improve this plugin are welcome.

## Notations Parsers

Each parser has its own ability to understand regular notations.
You should not try to cross-parse a notation set with wrong parser.
Since notations are written differently in various formats; we have tried to include their own parsers.

## Parsers Supported

Parser              | Readable Link                                   | Depends on
--------------------|-------------------------------------------------|-------------
[ABC-parser](https://github.com/MeesCode/ABC-parser/)          | [Quick Manual](references/abc/README.md)        | [About .abc Notation](https://en.wikipedia.org/wiki/ABC_notation), [.abc Standard v2.2](https://abcnotation.com/wiki/abc:standard:v2.2)
Alda Parser         | [Quick Manual](references/alda/README.md)       | [Alda-Lang](https://github.com/alda-lang/alda)
Bhatkhande Parser   | [Quick Manual](references/bhatkhande/README.md) | Expressions and song structure based macros
English Parser      | [Quick Manual](references/english/README.md)    | English Dialect
SARGAM Parser       | [Quick Manual](references/sargam/README.md)     | Hindustani and Carnatic Dialect

## Other readable links

- [History](references/HISTORY.md)
- [WHERE](references/WHERE.md)
- [ToDo](references/TODO.md)
- [Quick Manual](references/README.md) - how to write/format your notations?
