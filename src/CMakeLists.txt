# Lister les sources de manière claire et sûre
file(GLOB_RECURSE SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

add_executable(xsa ${SOURCES})

# Ajouter le chemin des headers
target_include_directories(xsa PRIVATE ${CMAKE_SOURCE_DIR}/include)
 