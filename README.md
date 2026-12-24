# Melody Editor

Select your appropriate parser.
Paste an existing notation in plain text format.
Edit your melody:
    - formatting
    - commenting
Update MIDI Clip.

Thats it!


`MelodyEditor` is designed to be multi purpose data entry tool to precisely build MIDI Clips in [LMMS](https://github.com/LMMS/lmms/). It accepts musical notations in humanly readable text format.

You may reuse your .abc, .alda, and other file formats as well.

This plugin is stable in [many aspects](references/HISTORY.md).
But some parsers may be developing. Yet, they are functional to huge extent.


## How To Compile?

Here are some instructions to [Compile MelodyEditor](references/LMMS.md) along with LMMS,
like other regular plugins.

Once compiled, you can open it from `Tools > Melody Editor`.


## How to get a help?

- Please ask or tag: [@anytizer](https://github.com/anytizer/melody-editor-so.lmms/issues) or any associated volunteers.
- Bring your ideas to further improve this plugin.


## But, I know different notation systems

- eg. [chiptune music tracker](https://github.com/tildearrow/furnace)
- eg. Virtual Piano Keyboard Notations
- Piano Letter Notes
- How to [write a parser that is compatible](references/PARSER.md) to Melody Editor?


## Notations Parsers

Each parser has its own ability to understand regular notations.
Always choose a correct parser suitable for your notations set.


## Available Parsers

Parser              | Readable Link                                   | Depends on
--------------------|-------------------------------------------------|-------------
[ABC-parser](https://github.com/MeesCode/ABC-parser/)          | [Quick Manual](references/abc/README.md)        | [About .abc Notation](https://en.wikipedia.org/wiki/ABC_notation), [.abc Standard v2.2](https://abcnotation.com/wiki/abc:standard:v2.2)
Alda Parser         | [Quick Manual](references/alda/README.md)       | [Alda-Lang](https://github.com/alda-lang/alda)
Bhatkhande / Macro Parser   | [Quick Manual](references/bhatkhande/README.md) | Expressions and song structure based macros
English Parser      | [Quick Manual](references/english/README.md)    | English Dialect
SARGAM Parser       | [Quick Manual](references/sargam/README.md)     | Hindustani and Carnatic Dialect


## Other readable links

- [History](references/HISTORY.md)
- [WHERE](references/WHERE.md)
- [ToDo](references/TODO.md)
- [Quick Manual](references/README.md) - how to write/format your notations?


## "Esoteric" Feature

Not everyone needs it; but those who want it: want it desperately for some reasons.


### For example:

- Restorage from existing and preserved melodies.
- A teacher wants to teach a song; producing tutorials.
- A music producer willing to store their notations in text format.
- Let other people play your song on their own musical instruments; by publishing your notations.
- Rapid Sketching & Brainstorming
- Precision of data entry
- Version Control
- Accessibility; assist visually impraired musicians
- Easy corrections
- Easy File Sharing & Embedding into documents
- Preview MIDIs if you are notations producer

If you want to become a part of it, welcome! It came out of an experient.

Unfortunately, this is NOT an official plugin artifact for LMMS.
Nor there is a way to distribute shared libraries.
So, you will have to build your own copy.
