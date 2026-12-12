cmake_minimum_required(VERSION 3.28)
project(ninfer_responses_host LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
get_filename_component(NINFER_ROOT ../.. ABSOLUTE)
find_package(Threads REQUIRED)
add_subdirectory(${NINFER_ROOT}/third_party/xgrammar xgrammar)
include(${NINFER_ROOT}/cmake/MediaSources.cmake)
set(NINFER_MEDIA_SOURCES_DIR ${NINFER_ROOT}/third_party/media-sources)
include(${NINFER_ROOT}/cmake/NinferMbedTLS.cmake)

# Compile the production wire adapter and its real host dependencies without the CUDA engine.
# Unused engine entry points are discarded; no protocol or generation implementation is stubbed.
add_library(responses_host STATIC
  ${NINFER_ROOT}/src/serve/openai_responses_request.cpp
  ${NINFER_ROOT}/src/serve/openai_responses_response.cpp
  ${NINFER_ROOT}/src/serve/openai_responses_state.cpp
  ${NINFER_ROOT}/src/serve/openai_responses_store.cpp
  ${NINFER_ROOT}/src/serve/openai_responses_replay.cpp
  ${NINFER_ROOT}/src/serve/openai_common.cpp
  ${NINFER_ROOT}/src/serve/structured_output.cpp
  ${NINFER_ROOT}/src/serve/request_validation.cpp
  ${NINFER_ROOT}/src/serve/translate.cpp
  ${NINFER_ROOT}/src/product/prompt_input/prompt_input.cpp
  ${NINFER_ROOT}/src/product/media_acquire/acquire.cpp
  ${NINFER_ROOT}/src/models/qwen3_5/frontend/digest.cpp
  ${NINFER_ROOT}/src/text/bad_words.cpp
  ${NINFER_ROOT}/src/text/banned_scripts.cpp
  ${NINFER_ROOT}/src/text/structured_output.cpp
  ${NINFER_ROOT}/src/text/schema_normalization.cpp
  ${NINFER_ROOT}/src/text/string_constraints.cpp)
target_include_directories(responses_host PUBLIC ${NINFER_ROOT}/src ${NINFER_ROOT}/include
  ${NINFER_ROOT}/third_party)
target_include_directories(responses_host PUBLIC ${NINFER_ROOT}/third_party/cpp-httplib)
target_compile_definitions(responses_host PUBLIC CPPHTTPLIB_MBEDTLS_SUPPORT)
target_link_libraries(responses_host PUBLIC ninfer_xgrammar Threads::Threads ${NINFER_MBEDTLS_TARGET})
if(MSVC)
  target_compile_options(responses_host PRIVATE /GL /Gy /Gw /utf-8 /bigobj)
else()
  target_compile_options(responses_host PRIVATE -ffunction-sections -fdata-sections)
endif()
enable_testing()
foreach(name IN ITEMS openai_responses openai_responses_store)
  add_executable(test_${name} ${NINFER_ROOT}/tests/test_${name}.cpp)
  target_link_libraries(test_${name} PRIVATE responses_host)
  if(MSVC)
    target_compile_options(test_${name} PRIVATE /Gy /Gw /utf-8 /bigobj)
    target_link_options(test_${name} PRIVATE /LTCG /OPT:REF)
  else()
    target_compile_options(test_${name} PRIVATE -ffunction-sections -fdata-sections)
    target_link_options(test_${name} PRIVATE -Wl,--gc-sections)
  endif()
  add_test(NAME ${name} COMMAND test_${name})
endforeach()

add_executable(check_request check_request.cpp)
target_link_libraries(check_request PRIVATE responses_host)
if(MSVC)
  target_compile_options(check_request PRIVATE /utf-8 /bigobj)
  target_link_options(check_request PRIVATE /LTCG /OPT:REF)
else()
  target_link_options(check_request PRIVATE -Wl,--gc-sections)
endif()
