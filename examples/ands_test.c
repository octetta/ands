#define ANDS_IMPLEMENTATION
#include "ands.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    int fn_calls;
    int chunk_ends;
    char last_fn[32];
    double last_arg0;
    double last_arg1;
    int last_argc;
} test_ctx_t;

static int on_ev(ands_t *s, int info) {
    test_ctx_t *ctx = (test_ctx_t *)ands_user(s);
    if (info == FUNCTION) {
        ctx->fn_calls++;
        snprintf(ctx->last_fn, sizeof(ctx->last_fn), "%s", ands_atom_name(s));
        ctx->last_argc = ands_arg_len(s);
        if (ctx->last_argc > 0) ctx->last_arg0 = ands_arg(s)[0];
        if (ctx->last_argc > 1) ctx->last_arg1 = ands_arg(s)[1];
    } else if (info == CHUNK_END) {
        ctx->chunk_ends++;
    }
    return 0;
}

int main(void) {
    assert(strcmp(ANDS_VERSION, "0.1.0") == 0);

    test_ctx_t ctx = {0};
    ands_t *p = ands_new(on_ev, &ctx);
    assert(p != NULL);

    char l1[] = "440 0.5 tone;";
    ands_consume(p, l1);
    assert(ctx.fn_calls == 1);
    assert(ctx.chunk_ends >= 1);
    assert(strcmp(ctx.last_fn, "tone") == 0);
    assert(ctx.last_argc == 2);
    assert(fabs(ctx.last_arg0 - 440.0) < 1e-6);
    assert(fabs(ctx.last_arg1 - 0.5) < 1e-6);

    char l2[] = "(1 2 3) ((4 5); [hello] [[ world];";
    ands_consume(p, l2);
    assert(ands_data_len(p) == 5);
    assert(fabs(ands_data(p)[4] - 5.0) < 1e-6);
    assert(strcmp(ands_string(p), "hello world") == 0);

    ands_free(p);
    printf("PASS ands v%s: atoms + args + arrays + strings verified\n", ANDS_VERSION);
    return 0;
}
