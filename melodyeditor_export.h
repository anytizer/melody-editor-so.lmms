#ifndef MELODYEDITOR_EXPORT_H
#define MELODYEDITOR_EXPORT_H

#ifdef MELODY_PARSER_STATIC_DEFINE
#  define MELODYEDITOR_EXPORT
#  define MELODY_PARSER_NO_EXPORT
#else
#  ifndef MELODYEDITOR_EXPORT
#    ifdef melody_parser_EXPORTS
        /* Building the library */
#      define MELODYEDITOR_EXPORT __declspec(dllexport)
#    else
        /* Using the library */
#      define MELODYEDITOR_EXPORT __declspec(dllimport)
#    endif
#  endif

#  ifndef MELODY_PARSER_NO_EXPORT
#    define MELODY_PARSER_NO_EXPORT
#  endif
#endif

#ifndef MELODY_PARSER_DEPRECATED
#  define MELODY_PARSER_DEPRECATED __declspec(deprecated)
#endif

#ifndef MELODY_PARSER_DEPRECATED_EXPORT
#  define MELODY_PARSER_DEPRECATED_EXPORT MELODYEDITOR_EXPORT MELODY_PARSER_DEPRECATED
#endif

#ifndef MELODY_PARSER_DEPRECATED_NO_EXPORT
#  define MELODY_PARSER_DEPRECATED_NO_EXPORT MELODY_PARSER_NO_EXPORT MELODY_PARSER_DEPRECATED
#endif

#if 0 /* DEFINE_NO_DEPRECATED */
#  ifndef MELODY_PARSER_NO_DEPRECATED
#    define MELODY_PARSER_NO_DEPRECATED
#  endif
#endif

#endif /* MELODYEDITOR_EXPORT_H */
