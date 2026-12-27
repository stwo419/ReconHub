cmake_minimum_required(VERSION 3.16)

if(MINGW AND EXISTS "D:/SDK/vcpkg/installed/x64-mingw-dynamic/share/protobuf/protobuf-config.cmake")
    list(PREPEND CMAKE_PREFIX_PATH "D:/SDK/vcpkg/installed/x64-mingw-dynamic")
endif()

project(recon_3D VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Network)

set(Protobuf_ROOT "" CACHE PATH "Protobuf installation prefix")
if(MINGW AND NOT Protobuf_ROOT AND EXISTS "D:/SDK/vcpkg/installed/x64-mingw-dynamic/share/protobuf/protobuf-config.cmake")
    set(Protobuf_ROOT "D:/SDK/vcpkg/installed/x64-mingw-dynamic")
endif()
if(Protobuf_ROOT)
    list(PREPEND CMAKE_PREFIX_PATH "${Protobuf_ROOT}")
    find_package(Protobuf 7.37.0 CONFIG REQUIRED)
else()
    find_package(Protobuf 7.37.0 REQUIRED)
endif()

qt_standard_project_setup(REQUIRES 6.10)

# Content of downloaded design from Figma to Qt or similar
if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/importedcontent/CMakeLists.txt")
    add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/importedcontent)
endif()

qt_add_executable(apprecon_3D
    main.cpp
)

set_target_properties(apprecon_3D PROPERTIES AUTORCC ON)

target_sources(apprecon_3D
    PRIVATE
        resource.qrc
)

qt_add_qml_module(apprecon_3D
    URI recon_3D
    QML_FILES
    Main.qml
    SetTaskInfo.qml
    Task0.qml
    ReconModel.qml
    SOURCES network.h network.cpp
    stateMechain.h
    protobuf/protocbuf.pb.cc protobuf/protocbuf.pb.h
    qmlInterface.h qmlInterface.cpp
    fileworker.h fileworker.cpp
    msgdeal.h msgdeal.cpp
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(apprecon_3D PROPERTIES
    #    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.apprecon_3D
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(apprecon_3D
    PRIVATE Qt6::Quick Qt6::Network protobuf::libprotobuf
)

if(WIN32)
    add_custom_command(TARGET apprecon_3D POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:apprecon_3D>
            $<TARGET_FILE_DIR:apprecon_3D>
        COMMAND_EXPAND_LISTS
    )
    if(Qt6_DIR)
        get_filename_component(QT_INSTALL_PREFIX "${Qt6_DIR}/../../.." ABSOLUTE)
        add_custom_command(TARGET apprecon_3D POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:apprecon_3D>/platforms"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT_INSTALL_PREFIX}/plugins/platforms/qwindows.dll"
                "$<TARGET_FILE_DIR:apprecon_3D>/platforms/qwindows.dll"
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${QT_INSTALL_PREFIX}/qml/QtQuick"
                "$<TARGET_FILE_DIR:apprecon_3D>/qml/QtQuick"
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${QT_INSTALL_PREFIX}/qml/QtQml"
                "$<TARGET_FILE_DIR:apprecon_3D>/qml/QtQml"
        )
    endif()
endif()

install(TARGETS apprecon_3D
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
