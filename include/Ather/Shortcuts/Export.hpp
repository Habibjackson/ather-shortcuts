#pragma once

#if defined(_WIN32)
#  if defined(ATHER_SHORTCUTS_STATIC)
#    define ATHER_SHORTCUTS_EXPORT
#  elif defined(BUILDING_ATHER_SHORTCUTS)
#    define ATHER_SHORTCUTS_EXPORT __declspec(dllexport)
#  else
#    define ATHER_SHORTCUTS_EXPORT __declspec(dllimport)
#  endif
#elif defined(__GNUC__) || defined(__clang__)
#  define ATHER_SHORTCUTS_EXPORT __attribute__((visibility("default")))
#else
#  define ATHER_SHORTCUTS_EXPORT
#endif
