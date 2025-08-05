
cmake_minimum_required(VERSION 3.16)

project(POS VERSION 0.1 LANGUAGES CXX)


set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets  WebEngineCore          # ✅ Important: core must come first
    WebEngineWidgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} COMPONENTS  Widgets  Sql)
find_package(libusb REQUIRED)
find_package(Qt6 REQUIRED COMPONENTS SerialPort)



set(PROJECT_SOURCES


)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(POS
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        pos_settings.h
        splashwin.h splashwin.cpp splashwin.ui
        glob_const.h
        app_settings.h
        logo_init.h logo_init.cpp
        settings.h
        settings.cpp
        dbase_m.h
        dbase_m.cpp
        splwin.h splwin.cpp splwin.ui
        customerdisplayman.h customerdisplayman.cpp
        mainwindow.h mainwindow.cpp mainwindow.ui
        status_barwidget.h status_barwidget.cpp status_barwidget.ui
        tab_closeablewidget.h winpref.cpp usersession_.cpp tab_widget.cpp tab_widget.h
        settingwidget.cpp settingwidget.ui messagehandler.cpp messagebus.cpp messagebus.h
        main.cpp
        login.cpp login.h login.ui
       image/images.qrc wincore.cpp  dbase_m.cpp message.cpp
       guiutil.cpp
       cashiercustomer_display.h cashiercustomer_display.cpp
       guimain/devmain.h guimain/devmain.cpp guimain/devmain.ui
       guimain/user_widget.h guimain/user_widget.cpp guimain/user_widget.ui
       usbtest/libusb/usb.cpp usbtest/libusb/usb.h
       about.h about.cpp about.ui
       user/user.h user/user.cpp user/user.ui
       user/changepassword.h user/changepassword.cpp user/changepassword.ui
#        testlib.cpp
    )



# Define target properties for Android with Qt 6 as:
#    set_property(TARGET POS APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(POS SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(POS
            ${PROJECT_SOURCES}
        )
    endif()
endif()

#target_link_libraries(POS PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_link_libraries(POS PRIVATE Qt${QT_VERSION_MAJOR}::Widgets
                       Qt${QT_VERSION_MAJOR}::Sql libusb::libusb Qt6::SerialPort)
##target_link_libraries(guilib PUBLIC Qt${QT_VERSION_MAJOR}::Widgets  Qt${QT_VERSION_MAJOR}::Sql)
#target_link_libraries(POS0 PUBLIC Qt${QT_VERSION_MAJOR}::Widgets libusb::libusb Qt6::SerialPort)




# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.POS)
endif()
set_target_properties(POS PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS POS
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(POS)
endif()
add_subdirectory(usbtest/libusb)
include_directories(guimain)
include_directories(user)



