# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 CactOS Project

# ==============================================================================
# CactPcre2-x86_64 — the PCRE2 8-bit library for CactOS
# ==============================================================================
#
# Upstream ships config.h.generic / pcre2.h.generic / pcre2_chartables.c.dist
# for hand builds; this CactOS build (the Cact addition) uses them against
# CactLibc.  No JIT, no 16/32-bit libraries.
#
#   build-meson/libpcre2-8.so   shared, fixed base 0x38000000 (libpcre2-8.ld)
#
#   meson setup build-meson --cross-file cross/x86_64-cact-clang.ini
#   ninja -C build-meson            # libpcre2-8.so
#   ninja -C build-meson stage      # .so + pcre2.h into LocalRepo
#   ninja -C build-meson pkg        # repo/pcre2-<ver>.cpkg
# ==============================================================================

project('cact-pcre2', 'c',
  version: '10.44',
  meson_version: '>=1.0.0',
  default_options: ['c_std=gnu99', 'warning_level=0', 'buildtype=plain'])

fs = import('fs')
bash = find_program('bash')
ld = find_program('ld')
python3 = find_program('python3')
src_root = meson.project_source_root()
build_root = meson.current_build_dir()

_cactlib = get_option('cactlib')
cactlib = _cactlib.startswith('/') ? _cactlib : src_root / _cactlib
_lr_lib = get_option('lr_lib')
lr_lib = _lr_lib.startswith('/') ? _lr_lib : src_root / _lr_lib
_cpkg_py = get_option('cpkg_py')
cpkg_py = _cpkg_py.startswith('/') ? _cpkg_py : src_root / _cpkg_py
cactlib_inc = cactlib / 'include'
if not fs.is_dir(cactlib_inc)
  error('CactLibc headers not found at ' + cactlib_inc)
endif

# Generated files (upstream's hand-build inputs).
pcre2_h = configure_file(input: 'src/pcre2.h.generic', output: 'pcre2.h', copy: true)
pcre2_chartables = configure_file(input: 'src/pcre2_chartables.c.dist',
                                  output: 'pcre2_chartables.c', copy: true)

pcre2_c_args = [
  '-ffreestanding', '-fno-stack-protector', '-nostdlib', '-nostdlibinc',
  '-D__CACT__', '-w',
  '-DPCRE2_CODE_UNIT_WIDTH=8', '-DHAVE_CONFIG_H',
  '-isystem', cactlib_inc,
  '-I' + (src_root / 'src'),
]

libpcre2_sources = files(
  'src/pcre2_auto_possess.c', 'src/pcre2_chkdint.c', 'src/pcre2_compile.c',
  'src/pcre2_config.c', 'src/pcre2_context.c', 'src/pcre2_convert.c',
  'src/pcre2_dfa_match.c', 'src/pcre2_error.c', 'src/pcre2_extuni.c',
  'src/pcre2_find_bracket.c', 'src/pcre2_maketables.c', 'src/pcre2_match.c',
  'src/pcre2_match_data.c', 'src/pcre2_newline.c', 'src/pcre2_ord2utf.c',
  'src/pcre2_pattern_info.c', 'src/pcre2_script_run.c', 'src/pcre2_serialize.c',
  'src/pcre2_string_utils.c', 'src/pcre2_study.c', 'src/pcre2_substitute.c',
  'src/pcre2_substring.c', 'src/pcre2_tables.c', 'src/pcre2_ucd.c',
  'src/pcre2_ucptables.c', 'src/pcre2_valid_utf.c', 'src/pcre2_xclass.c',
  'src/pcre2_jit_compile.c',
)

libpcre2_a = static_library('pcre2-8',
  libpcre2_sources + [pcre2_h, pcre2_chartables],
  c_args: pcre2_c_args,
  include_directories: include_directories('src'),
  pic: true)

libpcre2_so = custom_target('libpcre2-8-so',
  input: libpcre2_a,
  output: 'libpcre2-8.so',
  command: [ld, '-m', 'elf_x86_64', '-shared', '-nostdlib',
            '--hash-style=both', '-soname=libpcre2-8.so',
            '-T', src_root / 'libpcre2-8.ld', '-o', '@OUTPUT@',
            '--whole-archive', libpcre2_a, '--no-whole-archive'],
  depend_files: files('libpcre2-8.ld'),
  build_by_default: true)

# ------------------------------------------------------------------------------
# Stage into the image tree and build the package
# ------------------------------------------------------------------------------
include_dir = lr_lib / 'include'

run_target('stage',
  command: [bash, '-c',
            'set -e; D="$1"; I="$2"; SO="$3"; H="$4"; mkdir -p "$D" "$I"; ' +
            'cp -fL "$SO" "$D/libpcre2-8.so"; cp -f "$H" "$I/pcre2.h"',
            'bash', lr_lib, include_dir, libpcre2_so, pcre2_h])

pkg_src = src_root / 'pkg' / 'pcre2'
pkg_repo = src_root / 'repo'

run_target('pkg',
  command: [bash, '-c',
            'set -e; PD="$1"; PY="$2"; CPKG="$3"; REPO="$4"; SO="$5"; H="$6"; ' +
            'mkdir -p "$REPO"; rm -f "$REPO"/*.cpkg; rm -rf "$PD/payload"; ' +
            'mkdir -p "$PD/payload/lib" "$PD/payload/include"; ' +
            'cp -fL "$SO" "$PD/payload/lib/libpcre2-8.so"; ' +
            'cp -f "$H" "$PD/payload/include/pcre2.h"; ' +
            '"$PY" "$CPKG" build "$PD" --repo "$REPO"; "$PY" "$CPKG" index "$REPO"',
            'bash', pkg_src, python3.full_path(), cpkg_py, pkg_repo, libpcre2_so, pcre2_h])
