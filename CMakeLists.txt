cmake_minimum_required(VERSION 3.19)
project(TiendaElectronicos LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

set(PLATFORM_SOURCES "")
if(WIN32)
    set(PLATFORM_SOURCES "windows_icon.rc")
endif()

qt_add_executable(TiendaElectronicos
    WIN32 MACOSX_BUNDLE
    ${PLATFORM_SOURCES}
    main.cpp

    login.h
    login.cpp
    login.ui

    administrador.h
    administrador.cpp
    administrador.ui

    productos.h
    productos.cpp
    productos.ui

    producto.h
    producto.cpp

    usuarios.h
    usuarios.cpp
    usuarios.ui

    usuario.h
    usuario.cpp
    empleado.h empleado.cpp empleado.ui
    detalleventa.h detalleventa.cpp
    venta.h venta.cpp
    ventas.h ventas.cpp ventas.ui
    recursos.qrc
)

target_link_libraries(TiendaElectronicos
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS TiendaElectronicos
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET TiendaElectronicos
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
