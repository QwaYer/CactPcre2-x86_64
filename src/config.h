/*
 * config.h — the CactOS PCRE2 build configuration.
 *
 * Derived from upstream's config.h.generic: SUPPORT_PCRE2_8 selects the 8-bit
 * library, SUPPORT_UNICODE matches a stock PCRE2, SUPPORT_JIT gives GLib's
 * gregex.c the jit entry points it calls unconditionally, and the HAVE_*
 * macros are set for the headers/functions CactLibc provides.
 */
#ifndef PCRE2_CACT_CONFIG_H
#define PCRE2_CACT_CONFIG_H

#define PACKAGE_NAME "PCRE2"
#define PACKAGE_VERSION "10.44"
#define VERSION "10.44"

/* The 8-bit library, with Unicode and JIT. */
#define SUPPORT_PCRE2_8 1
#define SUPPORT_UNICODE 1
#define SUPPORT_JIT 1

/* Headers CactLibc provides. */
#define HAVE_INTTYPES_H 1
#define HAVE_LIMITS_H   1
#define HAVE_STDINT_H   1
#define HAVE_STDIO_H    1
#define HAVE_STDLIB_H   1
#define HAVE_STRING_H   1
#define HAVE_STRINGS_H  1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_UNISTD_H   1
#define HAVE_WCHAR_H    1

/* Functions CactLibc provides. */
#define HAVE_MEMMOVE 1
#define HAVE_STRERROR 1

/* No symbol-visibility tricks: everything is exported by default. */
#define PCRE2_EXPORT

/* Numeric defaults (upstream config.h.generic). */
#ifndef HEAP_LIMIT
#define HEAP_LIMIT 20000000
#endif
#ifndef LINK_SIZE
#define LINK_SIZE 2
#endif
#ifndef MATCH_LIMIT
#define MATCH_LIMIT 10000000
#endif
#ifndef MATCH_LIMIT_DEPTH
#define MATCH_LIMIT_DEPTH MATCH_LIMIT
#endif
#ifndef MAX_VARLOOKBEHIND
#define MAX_VARLOOKBEHIND 255
#endif
#ifndef NEWLINE_DEFAULT
#define NEWLINE_DEFAULT 2
#endif
#ifndef PARENS_NEST_LIMIT
#define PARENS_NEST_LIMIT 250
#endif
#ifndef MAX_NAME_COUNT
#define MAX_NAME_COUNT 10000
#endif
#ifndef MAX_NAME_SIZE
#define MAX_NAME_SIZE 128
#endif

#endif /* PCRE2_CACT_CONFIG_H */
