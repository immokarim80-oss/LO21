cmake_minimum_required(VERSION 3.10)
project(Harmonies LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Option pour activer/desactiver les tests (visible dans QtCreator)
option(BUILD_TESTS "Activer la compilation des tests" OFF)

# Liste des fichiers sources du jeu (sans main.cpp pour pouvoir le tester ailleurs)
set(GAME_LIB_SOURCES
    src/Carte.cpp
    src/Case.cpp
    src/Cube.cpp
    src/Emplacement.cpp
    src/Jeton.cpp
    src/Jeu.cpp
    src/Joueur.cpp
    src/Motif.cpp
    src/Partie.cpp
    src/Pioche.cpp
    src/PlateauCentral.cpp
    src/PlateauPersonnel.cpp
    src/Sac.cpp
)

set(HEADERS
    include/Harmonies/Carte.h
    include/Harmonies/Case.h
    include/Harmonies/Cube.h
    include/Harmonies/Emplacement.h
    include/Harmonies/Enums.h
    include/Harmonies/Jeton.h
    include/Harmonies/Jeu.h
    include/Harmonies/Joueur.h
    include/Harmonies/Motif.h
    include/Harmonies/Partie.h
    include/Harmonies/Pioche.h
    include/Harmonies/PlateauCentral.h
    include/Harmonies/PlateauPersonnel.h
    include/Harmonies/Sac.h
    include/Harmonies/HarmoniesException.h
)

# 1. EXECUTABLE PRINCIPAL
add_executable(Harmonies main.cpp ${GAME_LIB_SOURCES} ${HEADERS})
target_include_directories(Harmonies PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# 2. MODE TEST (Si l'option est active)
if(BUILD_TESTS)
    message(STATUS "Mode Test active : Compilation de HarmoniesTests")
    
    # On recupere tous les .cpp dans le dossier tests/
    file(GLOB_RECURSE TEST_SOURCES "tests/*.cpp")
    
    if(TEST_SOURCES)
        add_executable(HarmoniesTests ${TEST_SOURCES} ${GAME_LIB_SOURCES} ${HEADERS})
        target_include_directories(HarmoniesTests PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
        
        # Definition pour permettre au code de savoir qu'il est en mode test
        target_compile_definitions(HarmoniesTests PRIVATE HARMONIES_TEST_MODE)
    else()
        message(WARNING "BUILD_TESTS est ON mais aucun fichier .cpp n'a ete trouve dans le dossier 'tests/'")
    endif()
endif()
