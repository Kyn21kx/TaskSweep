#pragma once

enum class EError {
  Ok = 0,
  UninitializedOutReference = 1,
  NotEnoughArguments = 2,
  InvalidArgument = 3,
  NumberConversionFailed = 4,
  CouldNotOpen = 5,
  NotImplemented
};
