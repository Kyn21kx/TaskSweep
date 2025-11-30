#pragma once

#include "Assertions.h"
#include "Error.h"
#include <cassert>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <span>
namespace FileParser {
  namespace fs = std::filesystem;
  struct FileInfo {
    std::filesystem::path absolutePath;
    size_t size;
    size_t lineCount;
    bool isDirectory;
  };

  inline EError GetFileInfo(FileInfo* outFileInfo, const fs::path& filePath) {
    assert(outFileInfo != nullptr);
    outFileInfo->size = fs::file_size(filePath);
    outFileInfo->isDirectory = fs::is_directory(filePath);
    fs::absolute(filePath);
    return EError::Ok;
  }

  inline EError ReadFileIntoBuffer(std::span<char> buffer, FileInfo* fileInfoRef, bool nullTerminate = true){
    assert(buffer.size() > 0);
    assert(fileInfoRef != nullptr);

    std::ifstream fileHandle;
    fileHandle.open(fileInfoRef->absolutePath, std::ifstream::ios_base::in);
    fileHandle.read(buffer.data(), buffer.size());

    FAIL_COND_RET_V(fileHandle.is_open(), EError::CouldNotOpen);

    if (nullTerminate) {
      buffer[buffer.size() - 1] = 0;
    }

    fileHandle.close();
    return EError::Ok;
  }

  inline EError ReadFileMMap(char** buffer, const FileInfo* fileInfoRef) {
    return EError::NotImplemented;    
  }

}
