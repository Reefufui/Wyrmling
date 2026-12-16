add_library(LiteMath INTERFACE)
add_library(LiteMath::LiteMath ALIAS LiteMath)
target_include_directories(LiteMath SYSTEM INTERFACE
    "${PROJECT_SOURCE_DIR}/external/LiteMath"
)
