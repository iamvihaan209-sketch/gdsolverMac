#pragma once
// The game's own global variables the mod reads and writes: they are not members of any class, so no bindings carry them.
// Module-base-relative, for the GD 2.2091 executable only; used only after exe_guard accepted that executable.
// android64 (2.2091, libcocos2dcpp.so): the globals the inlined LCG (x * 214013 + 2531011) reads and stores back in GameToolbox::fast_rand (the trigger
// stream, base + 0x155aa88), GameObject::resetObject (the variance index, 0x155c680) and GJBaseGameLayer::init (the variance table, 0x155d2c0);
// tools/android_offsets.py finds each one the same way.
//
// The trigger random stream (an LCG) and its variation table: cfg `rngfix` / `rngseed` fix them on every attempt, which is what
// makes a level with random triggers repeatable (the solver's determinism rests on it).
#include <cstdint>

// (inside namespace gdoff, from gd_offsets.hpp)
#if defined(GEODE_IS_MACOS) && defined(__aarch64__)
// Mac arm64 (2.2091): the seed global. GameToolbox::fast_srand (m1 0x44d2a0 in the 2.2091 bindings) stores its argument with
// adrp 0x100ad1000 + 0x9f0, and getfast_srand (m1 0x44d2ac) reads the same word; the generator is the 0x343fd / 0x269ec3 LCG.
// Image offset 0x100ad19f0 - 0x100000000. Windows 2.209 is 0x90bf68 for the same global.
inline constexpr std::uintptr_t kSeedTriggerRva = 0xad19f0;
#else
inline constexpr std::uintptr_t kSeedTriggerRva = GDOFF(0x6c2e90, GD209(0x906f68, 0x90bf68), 0x155aa88);
#endif
#if defined(GEODE_IS_MACOS) && defined(__aarch64__)
// Not measured on macOS yet: 0 means skipped everywhere it is read or written (never write to base+0).
inline constexpr std::uintptr_t kSeedVarIndexRva = 0;
#else
inline constexpr std::uintptr_t kSeedVarIndexRva = GDOFF(0x6c2ee0, GD209(0x906fd8, 0x90bfd8), 0x155c680);
#endif
#if defined(GEODE_IS_MACOS) && defined(__aarch64__)
inline constexpr std::uintptr_t kSeedVarTableRva = 0;
#else
inline constexpr std::uintptr_t kSeedVarTableRva = GDOFF(0x6c2ef8, GD209(0x906ff0, 0x90bff0), 0x155d2c0);
#endif
