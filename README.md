# ands

Single-header C11 streaming RPN / DSL parser (**A**toms, **N**umbers, **D**efer, **S**trings, Arrays, Variables, Macros) (`v0.1.0`).

## What This Is

`ands.h` is a zero-dependency single-header C11 streaming lexer/parser that turns lines or chunks of text into structured callback events:
- **Numbers & Argument Stack**: accumulates floating-point args (plus `NAN` rest / tie sentinels) for the next atom.
- **Atoms & Macros**: dispatches `FUNCTION` callbacks with packed atom IDs/names, plus parameterized macro expansion.
- **Strings & Arrays**: supports `[text]` / `{text}` strings, `(1 2 3)` numeric arrays, and `((...` / `[[...` append forms.
- **Variables, Return Registers & Defer**: `$0..$127` locals/globals, `@0..@9` return registers, and `+N` / `~N` deferred chunks.

## Why I'd Use It

- **Drop-in tiny DSL parser**: build a command language, synth patch script, or hardware CLI in one header without Flex/Bison or heap churn.
- **Streaming-friendly**: handles multi-line inputs, comments (`#`), and `;` chunk boundaries cleanly.
- **Host-agnostic**: optional `ands_set_builtin_lookup(...)` hook lets your host keep realtime builtins separate from user macros.

## Where octetta Uses It

- **sk3** (`src/ands.h` / `src/ands.c`): parses the `skode` live-coding & DSP command language.

## Quick Example

```c
#define ANDS_IMPLEMENTATION
#include "ands.h"
#include <stdio.h>

static int on_event(ands_t *s, int info) {
    if (info == FUNCTION) {
        printf("fn=%s argc=%d\n", ands_atom_name(s), ands_arg_len(s));
    }
    return 0; /* clear args */
}

int main(void) {
    ands_t *p = ands_new(on_event, NULL);
    char line[] = "440 0.5 sine;";
    ands_consume(p, line);
    ands_free(p);
    return 0;
}
```

## Build & Test

```sh
make test
```

## License

MIT — see [LICENSE](LICENSE).
