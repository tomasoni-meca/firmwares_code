# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/home/eduardo-silva/.espressif/v6.0.1/esp-idf/components/bootloader/subproject"
  "/home/eduardo-silva/ProgramacaoBackup/Programacao/Estudos/Tomasoni_Boards/analog_output_0/build/bootloader"
  "/home/eduardo-silva/ProgramacaoBackup/Programacao/Estudos/Tomasoni_Boards/analog_output_0/build/bootloader-prefix"
  "/home/eduardo-silva/ProgramacaoBackup/Programacao/Estudos/Tomasoni_Boards/analog_output_0/build/bootloader-prefix/tmp"
  "/home/eduardo-silva/ProgramacaoBackup/Programacao/Estudos/Tomasoni_Boards/analog_output_0/build/bootloader-prefix/src/bootloader-stamp"
  "/home/eduardo-silva/ProgramacaoBackup/Programacao/Estudos/Tomasoni_Boards/analog_output_0/build/bootloader-prefix/src"
  "/home/eduardo-silva/ProgramacaoBackup/Programacao/Estudos/Tomasoni_Boards/analog_output_0/build/bootloader-prefix/src/bootloader-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/eduardo-silva/ProgramacaoBackup/Programacao/Estudos/Tomasoni_Boards/analog_output_0/build/bootloader-prefix/src/bootloader-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/eduardo-silva/ProgramacaoBackup/Programacao/Estudos/Tomasoni_Boards/analog_output_0/build/bootloader-prefix/src/bootloader-stamp${cfgdir}") # cfgdir has leading slash
endif()
