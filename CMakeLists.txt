cmake_minimum_required(VERSION 3.10)

# Nom du projet
project(LibVector VERSION 1.0 LANGUAGES C)

# Génération des fichiers
file(GLOB_RECURSE SRCS_MAIN src/main.c)
file(GLOB_RECURSE SRCS_LIB src/Lib/*)

# Création de la librairie
add_library(Vector STATIC ${SRCS_LIB})
#target_include_directories(Vector PUBLIC include) # si tu as des headers

# Création de l'exécutable
add_executable(VectorApp ${SRCS_MAIN})

# Lier l'exécutable à la librairie
target_link_libraries(VectorApp 
      debug Vector
      optimized Vector
      )
