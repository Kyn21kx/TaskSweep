#include "CommandLineParser.h"
#include <cstdint>
#include <cstdio>

int main(int argc, char **argv) {
  CommandLineArgs parsedArguments{};
  EError err = ParseArguments(&parsedArguments, argc, argv);
  if (err != EError::Ok) {
    fprintf(stderr, "Failed to parse command line arguments, error: %s\n",
            ERROR_NAMES[(int32_t)err].data());
    return (int32_t)err;
  }

  printf("ScanDir: %s, Token: %s, head: %d, tail: %d\n",
         parsedArguments.scanDirectory.c_str(),
         parsedArguments.commentToken.c_str(), parsedArguments.linesToShowAbove,
         parsedArguments.linesToShowBelow);

  // Get metadata for all files, then write them all

  return 0;
}
