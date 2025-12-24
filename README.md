
# FW_CAPON

## Overview
The evaluation kit “AIMEZ-V” estimates the positions and fall events of multiple people within the detection area.  
This algorithm is an implementation example that uses AiM’s ADC data output and applies the Capon method on an external MCU to achieve high-precision point cloud detection.  
It supports configurations that allow tilting in both azimuth and elevation directions, making it suitable for both wall-mounted and ceiling-mounted use cases.  
The included GUI not only displays detection results but also supports saving point cloud data and post-tracking data in CSV format.  
The Capon algorithm is provided as a library(`libaimez.a`) for ESP32-P4, enabling the use of high-precision point cloud information for the development of various algorithms.  

---

## Directory Structure
```
FW_CAPON/
├── components/
│   └── aimez/
│       ├── include/
│       │   └── lib_aimez.h       # Header for libaimez API
│       └── lib/
│           └── libaimez.a        # Precompiled Radar Signal Processing library
│
├── main/
│   ├── include/
│   │   ├── func_common.h         # Common utility functions
│   │   ├── func_csi.h            # CSI handling
│   │   ├── func_gpio.h           # GPIO control
│   │   ├── func_gptimer.h        # General-purpose timer
│   │   ├── func_pcnt.h           # Pulse counter
│   │   ├── func_pwm.h            # PWM control
│   │   ├── func_rfic.h           # RFIC interface
│   │   ├── func_spi.h            # SPI communication
│   │   ├── func_usb.h            # USB handling
│   │   ├── rfic_utils.h          # RFIC utilities
│   │   └── rficreg_table.h       # RFIC register table
│   │
│   └── src/
│       ├── func_csi.c            # CSI processing implementation
│       ├── func_gpio.c           # GPIO control implementation
│       ├── func_gptimer.c        # Timer control implementation
│       ├── func_pcnt.c           # Pulse counter implementation
│       ├── func_pwm.c            # PWM control implementation
│       ├── func_rfic.c           # RFIC control implementation (Main radar signal processing occurs here)
│       ├── func_spi.c            # SPI communication implementation
│       ├── func_usb.c            # USB communication implementation
│       ├── main.c                # Application entry point
│       └── rfic_utils.c          # RFIC utility implementation
│
└── README.md                     # Project overview and license information
```

---

This project includes the following open-source components:

- https://github.com/espressif/esp-dsp : Apache License 2.0
- https://github.com/espressif/esp-tinyusb : Apache License 2.0
- https://github.com/hathach/tinyusb : MIT License
- ESP-IDF core components : Apache License 2.0 (with additional subcomponents under BSD and CC0 licenses)

  Includes:
  - lwIP 0.3.8: https://github.com/ssrlive/lwip : (MIT License OR Apache License 2.0)
  - lwIP 2.1.3: http://savannah.nongnu.org/projects/lwip/ : BSD 3-clause "New" or "Revised" License
  - Newlib 4.4.0.20231231: http://sourceware.org/newlib/ : BSD and other licenses (see "Licenses" section)

The full license texts are available in the `THIRD-PARTY-LICENSES` file and the `LICENSE` file at the project root.

---

## License Overview

- **FW_CAPON project code**: MIT License

- **libaimez.a**: MIT License  
  - Internally uses **esp-dsp** (Apache License 2.0) and ESP-IDF drivers such as **esp_driver_cam**, **esp_driver_isp** (Apache License 2.0).

  - The esp-dsp component has **not been modified** in this distribution.
- **ESP-IDF core components**: Primarily Apache License 2.0, but includes files under:
  - BSD-2-Clause-Views
  - BSD-3-Clause
  - CC0-1.0
  - Unlicense
  - Includes:
    - lwIP 0.3.8: [https://github.com/ssrlive/lwip](https://github.com/ssrlive/lwip) : (MIT License OR Apache License 2.0)
    - lwIP 2.1.3: [http://savannah.nongnu.org/projects/lwip/](http://savannah.nongnu.org/projects/lwip/) : BSD 3-clause "New" or "Revised" License
    - Newlib 4.4.0.20231231: [http://sourceware.org/newlib/](http://sourceware.org/newlib/) : BSD and other licenses

- **Third-party components**: See table below

| Component       | License      |
|-----------------|--------------|
| aimez           | MIT          |
| esp-dsp         | Apache-2.0   |
| esp-tinyusb     | Apache-2.0   |
| tinyusb         | MIT          |
| ESP-IDF core    | Apache-2.0 + BSD + CC0 + Unlicense   |
| lwIP 0.3.8      | MIT OR Apache-2.0                          |
| lwIP 2.1.3      | BSD 3-clause "New" or "Revised" License    |
| Newlib 4.4.0    | BSD and other licenses    |

---

## IMPORTANT NOTICE

`FW_CAPON.zip` is a sample program for using `AIMEZ`. Therefore, we do not take any responsibility for its use.
This firmware package may also include third-party software as expressly specified in the software package subject to specific license terms from such third parties.
Such third-party software is supplied under specific license terms and is not subject to the terms and conditions of the license provided below.
By installing, copying, downloading, accessing, or otherwise using this software package, the recipient agrees to be bound by such license terms with regard to such third-party software.

---

## DISCLAIMER

THIS FIRMWARE IS PROVIDED TO YOU "AS IS", WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT OF
THIRD PARTY RIGHTS, AND WE SHALL NOT BE LIABLE FOR ANY LOSSES AND DAMAGES
WHICH MAY OCCUR THROUGH USE OF THIS SOFTWARE.
