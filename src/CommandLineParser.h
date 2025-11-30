#pragma once

#include "Assertions.h"
#include "Error.h"
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <string_view>

constexpr std::string_view ERROR_NAMES[] = {
  "Ok",
  "UninitializedOutReference",
  "NotEnoughArguments",
  "InvalidArgument",
  "NumberConversionFailed"
};

enum class EScanFlags : uint8_t {
  IncludeTodos = 1,
  IncludeNotes = 1 << 1,
  IncludeNYI = 1 << 2,
  IncludeBugs = 1 << 3

};

struct CommandLineArgs {
  std::filesystem::path scanDirectory;
  std::string commentToken = "//";
  std::filesystem::path outputPath;
  int8_t linesToShowAbove = 4;
  int8_t linesToShowBelow = 4;
  char fileExtension[10];
};

constexpr uint32_t Fnv1a(const char *data, const uint32_t length) {
  uint32_t hash = 0x811c9dc5;
  const uint32_t prime = 0x1000193;

  for (uint32_t i = 0; i < length; ++i) {
    uint8_t value = data[i];
    hash = hash ^ value;
    hash *= prime;
  }

  return hash;
}

constexpr uint32_t Fnv1a(const std::string_view &data) {
  return Fnv1a(data.data(), static_cast<uint32_t>(data.size()));
}

#define STEP_ENTRY(name) name = Fnv1a(#name)

enum class EArgumentStep : uint32_t {
  STEP_ENTRY(comment_token),
  STEP_ENTRY(output_path),
  STEP_ENTRY(tail_length),
  STEP_ENTRY(head_length),
  STEP_ENTRY(file_extension),
  STEP_ENTRY(preset)
};

inline EError ParseSingleArgument(char *arg, CommandLineArgs *refArgs) {
  char *statePtr = nullptr;
  char *entryKey = strtok_r(arg, "=", &arg);
  char *entryValue = strtok_r(arg, "=", &arg);
  FAIL_COND_RET_V(entryValue != nullptr, EError::NotEnoughArguments);

  EArgumentStep stepIndex =
      static_cast<EArgumentStep>(Fnv1a(entryKey, strlen(entryKey)));

  // Skipping validations for paths, since that's a caller's responsibility.
  // We just care about parsing the argument itself, its validity is up to
  // someone else
  switch (stepIndex) {
  case EArgumentStep::comment_token: {
    refArgs->commentToken = entryValue;
    break;
  }
  case EArgumentStep::output_path: {
    refArgs->outputPath = std::filesystem::path(entryValue);
    break;
  }
  case EArgumentStep::tail_length: {
    char *end;
    refArgs->linesToShowBelow = strtol(entryValue, &end, 10);
    bool numberParsed = end != entryValue && *end == '\0' && errno != ERANGE;
    FAIL_COND_RET_V(numberParsed, EError::NumberConversionFailed);
    break;
  }
  case EArgumentStep::head_length: {
    char *end;
    refArgs->linesToShowAbove = strtol(entryValue, &end, 10);
    bool numberParsed = end != entryValue && *end == '\0' && errno != ERANGE;
    FAIL_COND_RET_V(numberParsed, EError::NumberConversionFailed);
    break;
  }
  case EArgumentStep::file_extension: {
      
      break;
    }
  default:
    return EError::InvalidArgument;
  }

  return EError::Ok;
}

inline EError ParseArguments(CommandLineArgs *outResult, int32_t argc,
                             char **argv) {
  FAIL_COND_RET_V(outResult != nullptr, EError::UninitializedOutReference);
  FAIL_COND_RET_V(argc >= 2, EError::NotEnoughArguments);

  // First argument is a path
  outResult->scanDirectory = std::filesystem::path(argv[1]);


  for (int32_t i = 2; i < argc; i++) {
    EError err = ParseSingleArgument(argv[i], outResult);
    if (err != EError::Ok) {
      fprintf(stderr, "Ignoring argument %s with error: %s\n", argv[i], ERROR_NAMES[(int32_t)err].data());
    }
  }

  return EError::Ok;
}
