# Get the latest abbreviated commit hash of the working branch
execute_process(
  COMMAND git rev-parse --short HEAD
  WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
  OUTPUT_VARIABLE MELODYEDITOR_VERSION
  OUTPUT_STRIP_TRAILING_WHITESPACE
)
if(NOT MELODYEDITOR_VERSION)
  set(MELODYEDITOR_VERSION "Unknown")
endif()

# Generate MelodyeditorVersion.h in the source directory
configure_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/MelodyeditorVersion.h.in
  ${CMAKE_CURRENT_SOURCE_DIR}/MelodyeditorVersion.h
  @ONLY
)

include(BuildPlugin)

BUILD_PLUGIN(
    melodyeditor

    # export control: as library?
    melodyeditor_export.h
	MelodyEditorVersion.h # generated file

    # source files
    MelodyEditor.cpp
    MelodyEditorTextArea.cpp
    MelodyEditorView.cpp

    # dependenies
    src/includes/NotationsFormatter.cpp
    src/includes/Utilities.cpp

    # parsers
    src/parsers/ABCParser.cpp
    src/parsers/AldaParser.cpp
    src/parsers/BhatkhandeParser.cpp
    src/parsers/SimpleDialects.cpp
    src/parsers/SimpleParser.cpp
    src/parsers/StringReader.cpp

    # communicator to ABC parser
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

# For version
# target_include_directories(melodyeditor PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
