# This CMakeLists.txt defines the aimez component.
# - INCLUDE_DIRS: Header file paths for this component
# - REQUIRES: ESP-IDF drivers required by aimez
idf_component_register(
    SRCS 
        "" # No source files; this component uses a prebuilt library
    INCLUDE_DIRS 
        "include"
)

# Add the prebuilt library libaimez.a and specify its private dependencies
add_prebuilt_library(
    libaimez
    "${CMAKE_CURRENT_SOURCE_DIR}/lib/libaimez.a" 
    PRIV_REQUIRES 
        esp_driver_cam
        esp_driver_isp
)

# Link libaimez and the esp-dsp library to the aimez component
target_link_libraries(${COMPONENT_LIB} 
    INTERFACE
        libaimez
        "${CMAKE_BINARY_DIR}/esp-idf/espressif__esp-dsp/libespressif__esp-dsp.a"
)