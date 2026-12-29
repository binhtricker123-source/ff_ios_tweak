cmake_minimum_required(VERSION 3.20)
project(ff_ios_tweak LANGUAGES CXX OBJCXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(ff_ios_tweak SHARED
    src/Il2CppRuntimeDumper.cpp
    src/AimAssist.cpp
    src/EspOverlay.mm
    src/HudMenu.mm
    src/TweakMain.mm
)

target_include_directories(ff_ios_tweak PRIVATE src)
target_link_libraries(ff_ios_tweak PRIVATE
    "-framework Foundation"
    "-framework UIKit"
    "-framework CoreGraphics"
)
