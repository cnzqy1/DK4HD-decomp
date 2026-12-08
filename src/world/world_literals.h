#pragma once

#include <assert.h>

#define WORLD_HEADER(bytes, filename) WORLD_DEBUG(bytes, L"f:\\work\\daikoukai4\\svn\\trunk\\source\\" L##filename)

// Store each literal at its original offset so equal text at different
// addresses remains distinguishable to callers of the exported getters.
#define WORLD_JOIN_IMPL(left, right) left##right
#define WORLD_JOIN(left, right) WORLD_JOIN_IMPL(left, right)
#define WORLD_DEBUG(bytes, text) WORLD_GETTER(bytes, WORLD_JOIN(header_, __LINE__), text)
#define WORLD_GETTER(bytes, field, text) wchar_t field[(bytes) / sizeof(wchar_t)];
#define WORLD_NAME(bytes, field, text) char field[bytes];
struct WorldLiteralPool {
#include "world_literals.inc"
};
static_assert(sizeof(WorldLiteralPool) == (WORLD_SCENARIO == 0 ? 0x24f3c : 0x24f4c), "World literal pool size");

#undef WORLD_GETTER
#undef WORLD_NAME
#define WORLD_GETTER(bytes, field, text) text,
#define WORLD_NAME(bytes, field, text) text,
static const WorldLiteralPool worldLiterals = {
#include "world_literals.inc"
};
#undef WORLD_JOIN
#undef WORLD_JOIN_IMPL
#define WORLD_ASSERT_ARGUMENTS(key, expr) worldLiterals.key##_expression, worldLiterals.key##_file

#undef WORLD_NAME
#undef WORLD_GETTER
#undef WORLD_DEBUG
#undef WORLD_HEADER
#undef WORLD_SCENARIO

#define DK4_ASSERT_AT(key, expr, line_num) \
    (void)((!!(expr)) || (_wassert(WORLD_ASSERT_ARGUMENTS(key, expr), (unsigned)(line_num)), 0))
