set(ENABLE_ROOUNFOLD OFF CACHE BOOL "Enable RooUnfold support")

if (ENABLE_ROOUNFOLD)
  message(STATUS "RooUnfold support enabled")
  find_package(RooUnfold REQUIRED)
endif()
