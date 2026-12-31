include(BuildPlugin)

BUILD_PLUGIN(
    melodyeditor

    # Source files
    MelodyEditor.cpp
    MelodyEditorTextArea.cpp
    MelodyEditorView.cpp

    src/includes/NotationsFormatter.cpp
    src/includes/Utilities.cpp

    src/parsers/ABCParser.cpp
    src/parsers/AldaParser.cpp
    src/parsers/BhatkhandeParser.cpp
    src/parsers/SimpleDialects.cpp
    src/parsers/SimpleParser.cpp
    src/parsers/StringReader.cpp

    # ABC parser
    ABC-parser/abc_parser.c

    # Headers
    src/parsers/AbstractParser.h

    MOCFILES
        MelodyEditor.h
        MelodyEditorTextArea.h
        MelodyEditorView.h

        src/includes/NotationsFormatter.h
        src/includes/Utilities.h

        src/parsers/AbstractParser.h
        src/parsers/SimpleDialects.h

        ABC-parser/abc_parser.h

    EMBEDDED_RESOURCES
        src/assets/logo.svg
        src/assets/logo.ico

        # Notation System Icons
        src/assets/ns-abc.svg
        src/assets/ns-alda.svg
        src/assets/ns-bhatkhande.svg
        src/assets/ns-english.svg
        src/assets/ns-hindustani.svg
        src/assets/ns-carnatic.svg
)