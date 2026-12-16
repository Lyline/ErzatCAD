find_package(GTest CONFIG REQUIRED)
find_package(cwt-cucumber CONFIG REQUIRED)

add_executable(test_document
    test_document.cpp
)
target_link_libraries(test_document
        PRIVATE
            erzatcad::domain
            GTest::gtest_main
)
add_test(NAME test_document COMMAND test_document)


add_executable(cucumber_domain_smoke
    cucumber_steps.cpp
)
target_link_libraries(cucumber_domain_smoke
    PRIVATE
        erzatcad::domain
        cwt-cucumber::cwt-cucumber
)
add_test(
        NAME cucumber_domain_smoke
        COMMAND cucumber_domain_smoke ${CMAKE_CURRENT_SOURCE_DIR}/features
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)