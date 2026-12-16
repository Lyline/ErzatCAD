add_library(erzatcad_domain
    src/document.cpp
)
add_library(erzatcad::domain ALIAS erzatcad_domain)

target_include_directories(erzatcad_domain
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_features(erzatcad_domain PUBLIC cxx_std_20)

find_package(OpenCASCADE CONFIG REQUIRED)
target_link_libraries(erzatcad_domain
        PUBLIC
            TKernel
        TKMath
        TKG2d
        TKG3d
        TKGeomBase
        TKBRep
        TKGeomAlgo
        TKTopAlgo
        TKPrim
        TKBO
        TKBool
        TKFillet
        TKShHealing
        TKXSBase
        TKDESTEP
)

add_subdirectory(tests)