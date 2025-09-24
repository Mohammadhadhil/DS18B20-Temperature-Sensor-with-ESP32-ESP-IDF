# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "D:/UTECH/Utech_FW/toolchain/esp/v5.4.1/esp-idf/components/bootloader/subproject")
  file(MAKE_DIRECTORY "D:/UTECH/Utech_FW/toolchain/esp/v5.4.1/esp-idf/components/bootloader/subproject")
endif()
file(MAKE_DIRECTORY
  "D:/UTECH/JOB/PROJECTS/DPL UNIVERSAL GLOVES BIYAGAM/DS18B20 Temperature Sensor with ESP32 ESP-IDF/build/bootloader"
  "D:/UTECH/JOB/PROJECTS/DPL UNIVERSAL GLOVES BIYAGAM/DS18B20 Temperature Sensor with ESP32 ESP-IDF/build/bootloader-prefix"
  "D:/UTECH/JOB/PROJECTS/DPL UNIVERSAL GLOVES BIYAGAM/DS18B20 Temperature Sensor with ESP32 ESP-IDF/build/bootloader-prefix/tmp"
  "D:/UTECH/JOB/PROJECTS/DPL UNIVERSAL GLOVES BIYAGAM/DS18B20 Temperature Sensor with ESP32 ESP-IDF/build/bootloader-prefix/src/bootloader-stamp"
  "D:/UTECH/JOB/PROJECTS/DPL UNIVERSAL GLOVES BIYAGAM/DS18B20 Temperature Sensor with ESP32 ESP-IDF/build/bootloader-prefix/src"
  "D:/UTECH/JOB/PROJECTS/DPL UNIVERSAL GLOVES BIYAGAM/DS18B20 Temperature Sensor with ESP32 ESP-IDF/build/bootloader-prefix/src/bootloader-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "D:/UTECH/JOB/PROJECTS/DPL UNIVERSAL GLOVES BIYAGAM/DS18B20 Temperature Sensor with ESP32 ESP-IDF/build/bootloader-prefix/src/bootloader-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "D:/UTECH/JOB/PROJECTS/DPL UNIVERSAL GLOVES BIYAGAM/DS18B20 Temperature Sensor with ESP32 ESP-IDF/build/bootloader-prefix/src/bootloader-stamp${cfgdir}") # cfgdir has leading slash
endif()
