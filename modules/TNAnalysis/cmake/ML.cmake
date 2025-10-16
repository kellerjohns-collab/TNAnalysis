include(FetchContent)
FetchContent_Declare(
  onnxruntime
  URL        https://github.com/microsoft/onnxruntime/releases/download/v1.20.1/onnxruntime-linux-x64-1.20.1.tgz
  URL_HASH   MD5=22dbe9d8833d5c7221f8af0e011ac93d
  OVERRIDE_FIND_PACKAGE
)

FetchContent_GetProperties(onnxruntime)

if(NOT onnxruntime_POPULATED)
  FetchContent_MakeAvailable(onnxruntime)

  set(onnxruntime_INCLUDE ${onnxruntime_SOURCE_DIR}/include)
  set(onnxruntime_LIB "${onnxruntime_SOURCE_DIR}/lib/libonnxruntime.so.1.20.1")

  tn_install_library(${onnxruntime_LIB})
  tn_install_library("${onnxruntime_SOURCE_DIR}/lib/libonnxruntime.so.1")
  tn_install_library("${onnxruntime_SOURCE_DIR}/lib/libonnxruntime.so")
endif()
