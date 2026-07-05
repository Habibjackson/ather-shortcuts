if(BUILD_TESTING)
    find_package(GTest REQUIRED)

    add_executable(ather-shortcuts-tests
        TestShortcutService.cpp
    )

    target_link_libraries(ather-shortcuts-tests
        PRIVATE
            Ather::Shortcuts
            GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(ather-shortcuts-tests)
endif()
