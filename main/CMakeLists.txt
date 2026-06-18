# main/CMakeLists.txt
file(GLOB_RECURSE UI_SOURCES 
  "${CMAKE_CURRENT_SOURCE_DIR}/ui/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/ui/*.c"
)
idf_component_register(
  SRCS
    ${UI_SOURCES}
    "main.c"
    "examples.c"
  
  INCLUDE_DIRS
    "."
    "ui"
  
  REQUIRES
    esp_lvgl_port
    lvgl
)
