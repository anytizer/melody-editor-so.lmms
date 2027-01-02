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

# Generate MelodyEditorVersion.h in the source directory
configure_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/MelodyEditorVersion.h.in
  ${CMAKE_CURRENT_SOURCE_DIR}/MelodyEditorVersion.h
  @ONLY
)

include(BuildPlugin)

BUILD_PLUGIN(
    melodyeditor

    # export control: as library?
    melodyeditor_export.h # dynamic values
    MelodyEditorVersion.h # generated file
    
    # dependenies
    src/includes/NotationsFormatter.cpp
    src/includes/Utilities.cpp

    # Headers
    src/parsers/AbstractParser.h
    src/parsers/ABCParser.h
    src/parsers/AldaParser.h
    src/parsers/BhatkhandeParser.h
    src/parsers/SimpleDialects.h
    src/parsers/SimpleParser.h

    # parsers
    src/parsers/StringReader.cpp
    src/parsers/ABCParser.cpp
    src/parsers/AldaParser.cpp
    src/parsers/BhatkhandeParser.cpp
    src/parsers/SimpleDialects.cpp
    src/parsers/SimpleParser.cpp
    
    # communicator to ABC parser
    ABC-parser/abc_parser.c

    # source files
    MelodyEditor.cpp
    MelodyEditorTextArea.cpp
    MelodyEditorView.cpp
    
    MOCFILES
        MelodyEditor.h
        MelodyEditorTextArea.h
        MelodyEditorView.h
        
		src/includes/NotationsFormatter.h
        src/includes/Utilities.h

        src/parsers/AbstractParser.h
		src/parsers/ABCParser.h
        src/parsers/AldaParser.h
        src/parsers/BhatkhandeParser.h
        src/parsers/SimpleDialects.h
        src/parsers/SimpleParser.h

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
