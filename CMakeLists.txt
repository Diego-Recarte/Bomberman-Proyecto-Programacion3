cmake_minimum_required(VERSION 3.16)

project(Bomberman_22541083_22441370 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Multimedia Network)

add_executable(${PROJECT_NAME}
    controladorjuego.h controladorjuego.cpp

    main.cpp

    boton.h boton.cpp

    Jugador/jugador.h Jugador/jugador.cpp
    Jugador/controladorjugador.h Jugador/controladorjugador.cpp

    Item/tipoitem.h Item/tipoitem.cpp
    Item/pilaitem.h Item/pilaitem.cpp
    Item/sistemaitems.h Item/sistemaitems.cpp

    Bombas/bomba.h Bombas/bomba.cpp
    Bombas/nodobomba.h Bombas/nodobomba.cpp
    Bombas/colabomba.h Bombas/colabomba.cpp
    Bombas/sistemaexplosion.h Bombas/sistemaexplosion.cpp
    Bombas/sistemabombas.h Bombas/sistemabombas.cpp

    MapaYCasillas/mapa.h MapaYCasillas/mapa.cpp
    MapaYCasillas/celda.h MapaYCasillas/celda.cpp

    Enemigos/enemigoAleatorio.h Enemigos/enemigoAleatorio.cpp
    Enemigos/gestorenemigos.h Enemigos/gestorenemigos.cpp Enemigos/nodoenemigo.h
    Recursos.qrc
    Sockets/descubridorred.h Sockets/descubridorred.cpp
    Sockets/clientesockets.h Sockets/clientesockets.cpp
    Sockets/gestorsockets.h Sockets/gestorsockets.cpp

    Panel/panelvida.h Panel/panelvida.cpp
    Panel/panelitems.h Panel/panelitems.cpp
    Panel/panelcuenta.h Panel/panelcuenta.cpp
    Panel/paneltrofeos.h Panel/paneltrofeos.cpp

    Enemigos/enemigoPersecutor.h Enemigos/enemigoPersecutor.cpp
    Enemigos/fantasma.h Enemigos/fantasma.cpp
    Enemigos/enemigoelite.h Enemigos/enemigoelite.cpp

    Usuario/usuario.h Usuario/usuario.cpp
    Usuario/listausuarios.h Usuario/listausuarios.cpp
    Usuario/nodousuario.h Usuario/nodousuario.cpp
    Usuario/sistemausuarios.h Usuario/sistemausuarios.cpp

    Ventanas/ventanajuego.h Ventanas/ventanajuego.cpp
    Ventanas/popout.h Ventanas/popout.cpp
    Ventanas/ventanaprincipal.h Ventanas/ventanaprincipal.cpp
    Ventanas/ventanamenu.h Ventanas/ventanamenu.cpp
    Ventanas/ventanabienvenida.h Ventanas/ventanabienvenida.cpp
    Ventanas/ventanainiciosesion.h Ventanas/ventanainiciosesion.cpp
    Ventanas/ventanaregistro.h Ventanas/ventanaregistro.cpp
    Ventanas/ventanaseleccionnivel.h Ventanas/ventanaseleccionnivel.cpp

    Ventanas/ventanavictoria.h Ventanas/ventanavictoria.cpp
    Ventanas/ventanaderrota.h Ventanas/ventanaderrota.cpp
    Ventanas/ventanamodounjugador.h Ventanas/ventanamodounjugador.cpp
    Ventanas/ventanacazafortuna.h Ventanas/ventanacazafortuna.cpp
    Ventanas/ventanatipojuego.h Ventanas/ventanatipojuego.cpp
    Ventanas/ventanacooperativo.h Ventanas/ventanacooperativo.cpp

    Ventanas/ventanaranking.h Ventanas/ventanaranking.cpp
    Ventanas/ventanaajustes.h Ventanas/ventanaajustes.cpp
    Ventanas/ventanainstrucciones.h Ventanas/ventanainstrucciones.cpp

    nivel.h nivel.cpp
    gestoraudio.h gestoraudio.cpp
    Animaciones/animadorjugador.h Animaciones/animadorjugador.cpp
    Animaciones/animadorenemigo.h Animaciones/animadorenemigo.cpp


    trofeos.h trofeos.cpp

    mejoras.h mejoras.cpp
    Ventanas/listasala.h Ventanas/listasala.cpp



)

target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/Bombas"
    "${CMAKE_CURRENT_SOURCE_DIR}/Enemigos"
    "${CMAKE_CURRENT_SOURCE_DIR}/Jugador"
    "${CMAKE_CURRENT_SOURCE_DIR}/Item"
    "${CMAKE_CURRENT_SOURCE_DIR}/MapaYCasillas"
    "${CMAKE_CURRENT_SOURCE_DIR}/Ventanas"
    "${CMAKE_CURRENT_SOURCE_DIR}/Usuario"
    "${CMAKE_CURRENT_SOURCE_DIR}/Panel"
    "${CMAKE_CURRENT_SOURCE_DIR}/Animaciones"
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Widgets
    Qt6::Multimedia
    Qt6::Network
)

include(GNUInstallDirs)
install(TARGETS ${PROJECT_NAME}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
