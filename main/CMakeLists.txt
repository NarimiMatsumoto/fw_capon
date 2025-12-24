# This CMakeLists.txt defines the main component of the ESP-IDF project.
# - SRCS: Source files for main logic, RFIC functions, and USB handling
# - INCLUDE_DIRS: Header file search paths
# - REQUIRES: Dependencies on other ESP-IDF components and custom libraries
idf_component_register(
    SRCS 
        src/main.c
        src/rfic_utils.c
        src/func_rfic.c
        src/func_usb.c
        src/func_spi.c
        src/func_gpio.c
        src/func_csi.c
        src/func_gptimer.c
        src/func_pwm.c
        src/func_pcnt.c
    INCLUDE_DIRS 
        include
    REQUIRES 
        esp_mm
        esp_timer
        usb
        esp_driver_spi
        esp_driver_gpio
        esp_driver_isp
        esp_driver_cam
        esp_driver_gptimer
        esp_driver_ledc
        esp_driver_pcnt
        aimez
)

