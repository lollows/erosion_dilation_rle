#***************************************************************
#
# @file
# @author fesc
# @date   Apr 14 2008
# @par    Copyright: &copy; Datacon 2008-2012
#              all rights reserved
#
# $Id: CMakeLists.txt 1 2012-09-05 10:26:59Z fesc $
#
# @brief  Setzt ein kleines Testbeispiel auf
#
#***************************************************************

# default verbosity for the (here unused) CImg debug output
if(NOT DEFINED CIMG_ENABLE_DEBUG)
  set(CIMG_ENABLE_DEBUG 0)
endif()

configure_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/config.h.cmake
  ${CMAKE_CURRENT_BINARY_DIR}/config.h
)

include_directories(
  ${PROJECT_SOURCE_DIR}/iplplus/include
  ${PROJECT_BINARY_DIR}/iplplus/include
  ${CMAKE_CURRENT_BINARY_DIR}
)

# Headless demo used by the Google Colab notebook (and CI). It writes the
# result images through PictImage::save(), which is compiled with
# `cimg_display 0`, so it needs neither an X11 display nor the CImg board.
# Because of that it is always built, independent of IPL_BOARD_CIMG.
add_executable(colab_demo colab_demo.cc)
target_link_libraries(colab_demo iplplus)

if(IPL_BOARD_CIMG)
  # scratch board
  add_executable(ipltest main.cc)
  target_link_libraries(ipltest iplplus ${CIMG_LIBRARIES})
else()
  message(STATUS "iplplus configured w/o CImgBoard, skipping the ipltest example")
endif()
