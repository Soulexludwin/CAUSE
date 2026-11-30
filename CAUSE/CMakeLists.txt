cmake_minimum_required(VERSION 3.20)
project(CAUSE LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

option(CAUSE_ENABLE_AUDIO "Habilita voz offline (Vosk + PortAudio)" ON)

find_package(PkgConfig QUIET)
find_package(OpenCV REQUIRED COMPONENTS core imgproc videoio highgui)
find_package(nlohmann_json CONFIG REQUIRED)

# dlib: usa o pacote CMake se existir; senão cai para o pkg-config (Arch/CachyOS)
find_package(dlib CONFIG QUIET)
if(NOT dlib_FOUND)
  pkg_check_modules(DLIB REQUIRED dlib-1)
endif()

file(GLOB_RECURSE CAUSE_SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(cause ${CAUSE_SOURCES})
target_include_directories(cause PRIVATE src)
target_link_libraries(cause PRIVATE ${OpenCV_LIBS} nlohmann_json::nlohmann_json)

if(dlib_FOUND)
  target_link_libraries(cause PRIVATE dlib::dlib)
else()
  target_include_directories(cause PRIVATE ${DLIB_INCLUDE_DIRS})
  target_link_directories(cause PRIVATE ${DLIB_LIBRARY_DIRS})
  target_link_libraries(cause PRIVATE ${DLIB_LIBRARIES})
endif()

if(MSVC)
  target_compile_options(cause PRIVATE /W4 /utf-8)
else()
  target_compile_options(cause PRIVATE -Wall -Wextra)
endif()

if(CAUSE_ENABLE_AUDIO)
  if(WIN32)
    find_package(portaudio CONFIG REQUIRED)
    target_link_libraries(cause PRIVATE portaudio)
  else()
    pkg_check_modules(PORTAUDIO REQUIRED portaudio-2.0)
    target_include_directories(cause PRIVATE ${PORTAUDIO_INCLUDE_DIRS})
    target_link_libraries(cause PRIVATE ${PORTAUDIO_LIBRARIES})
  endif()

  find_path(VOSK_INCLUDE_DIR vosk_api.h PATHS ${CMAKE_SOURCE_DIR}/third_party/vosk REQUIRED)
  find_library(VOSK_LIBRARY NAMES vosk libvosk PATHS ${CMAKE_SOURCE_DIR}/third_party/vosk REQUIRED)
  target_compile_definitions(cause PRIVATE CAUSE_WITH_AUDIO=1)
  target_include_directories(cause PRIVATE ${VOSK_INCLUDE_DIR})
  target_link_libraries(cause PRIVATE ${VOSK_LIBRARY})
  if(UNIX)   # permite achar libvosk.so em third_party/vosk e ao lado do executável
    set_target_properties(cause PROPERTIES
      BUILD_RPATH "${CMAKE_SOURCE_DIR}/third_party/vosk;$ORIGIN")
  endif()
endif()

# Copia config e modelos para ao lado do executável
add_custom_command(TARGET cause POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/config $<TARGET_FILE_DIR:cause>/config
  COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/models $<TARGET_FILE_DIR:cause>/models)
