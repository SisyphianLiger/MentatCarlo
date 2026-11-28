cmake_minimum_required(VERSION 3.30)
project(MentatCarlo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(glfw3 3.3 REQUIRED)
find_package(OpenGL REQUIRED)

set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/libraries/imgui)
set(IMGUI_MODULE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/libraries/imgui-module)
set(IMPLOT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/libraries/implot)

set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)
set(IMPLOT_SOURCES 
    ${IMPLOT_DIR}/implot.cpp
    ${IMPLOT_DIR}/implot_items.cpp
    ${IMPLOT_DIR}/implot_demo.cpp 
)

add_executable(MentatCarlo 
    src/main.cpp
    src/app.cpp
    src/plotdata.cpp
    src/futuredates.cpp
    ${IMGUI_SOURCES}
    ${IMPLOT_SOURCES}
)

# imgui_internal.cppm is left out: it doesn't match this ImGui version.
target_sources(MentatCarlo PUBLIC
    FILE_SET CXX_MODULES FILES
    ${IMGUI_MODULE_DIR}/generated/imgui.cppm
    ${IMGUI_MODULE_DIR}/generated/backends/imgui_impl_glfw.cppm
    ${IMGUI_MODULE_DIR}/generated/backends/imgui_impl_opengl3.cppm
)

target_include_directories(MentatCarlo PRIVATE 
    src
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
    ${IMPLOT_DIR}
)


target_link_libraries(MentatCarlo PRIVATE 
    glfw
    OpenGL::GL
    filereader
    montecarlo
)

target_compile_definitions(MentatCarlo PRIVATE MENTAT_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data/sp500")

add_library(filereader STATIC
    libraries/filereader/pricehistory.cpp
    libraries/filereader/filereader.cpp
    libraries/filereader/priceparser.cpp
    libraries/filereader/csvparser.cpp
    libraries/filereader/tsvparser.cpp
    libraries/filereader/txtparser.cpp
    libraries/filereader/parserregistry.cpp
    libraries/filereader/formatdetector.cpp
    libraries/filereader/fileimport.cpp
)
target_include_directories(filereader PUBLIC libraries/filereader)

# Monte Carlo engine: plain C++, no window.
add_library(montecarlo STATIC
    libraries/montecarlo/estimate.cpp
    libraries/montecarlo/returns.cpp
    libraries/montecarlo/forecast.cpp
    libraries/montecarlo/simparams.cpp
    libraries/montecarlo/simresult.cpp
    libraries/montecarlo/simulate.cpp
    libraries/montecarlo/percentile.cpp
    libraries/montecarlo/bands.cpp
)
target_include_directories(montecarlo PUBLIC libraries/montecarlo)
target_link_libraries(montecarlo PUBLIC filereader)

include(${CMAKE_CURRENT_SOURCE_DIR}/local.cmake OPTIONAL)
