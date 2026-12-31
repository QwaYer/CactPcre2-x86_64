# План работ: CactPcre2 x86_64 (порт PCRE2 — зависимость sway)

Форк upstream **PCRE2 10.44** (нужен sway). Собирается только **8-битная**
библиотека (`libpcre2-8`), **с JIT** (GLib 2.88 зовёт `pcre2_jit_*`
безусловно); 16/32-битные библиотеки не собираются.

## Решения

1. **Своя сборка (meson)** из `src/` — upstream шлёт `config.h.generic`,
   `pcre2.h.generic`, `pcre2_chartables.c.dist` именно для ручных сборок.
2. **`src/config.h` пинуется** (upstream генерирует autotools/CMake):
   `SUPPORT_PCRE2_8`, `SUPPORT_UNICODE`, HAVE_* (заголовки/функции CactLibc),
   `PCRE2_EXPORT` (пустой — без visibility), числовые дефолты
   (`LINK_SIZE`, `MATCH_LIMIT*`, `HEAP_LIMIT`, `NEWLINE_DEFAULT`,
   `PARENS_NEST_LIMIT`, `MAX_NAME_*`, `MAX_VARLOOKBEHIND`).
3. **`-DHAVE_CONFIG_H`** обязателен (иначе `config.h` не включается) и
   `-DPCRE2_CODE_UNIT_WIDTH=8`.
4. **`pcre2.h`** — копия `pcre2.h.generic`; `pcre2_chartables.c` — из `.dist`.
5. **База `0x38000000`**, soname `libpcre2-8.so`.

## Что сделано

- **Сборка:** `build-meson/libpcre2-8.so` — ELF64/DYN,
  `SONAME=libpcre2-8.so`, база `0x38000000`.
- **Стейдж:** `LocalRepo/lib/libpcre2-8.so` + `include/pcre2.h`.
- **Пакет:** `repo/pcre2-10.44.cpkg` (2 файла).
- **Smoke:** TU с `#include <pcre2.h>` (PCRE2_CODE_UNIT_WIDTH 8) компилируется.

## Дальше

glib-стек (glib → freetype/fontconfig/fribidi/harfbuzz → cairo → pango →
gdk-pixbuf), потом сам `sway`.
