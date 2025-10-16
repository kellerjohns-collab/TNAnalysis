set(ENABLE_FASTJET OFF CACHE BOOL "Enable FastJet support")

if (ENABLE_FASTJET)
  message(STATUS "FastJet support enabled")
  find_package(FastJet REQUIRED)
endif()
