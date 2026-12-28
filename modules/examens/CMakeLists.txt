# Module Examens et surveillances : bibliothèque, application console et programme de vérification.
#
# Les sources de la bibliothèque sont toutes les .cpp de src/ (couches common, domaine, service,
# interface...). Une nouvelle classe est prise en compte sans modifier ce fichier :
# CONFIGURE_DEPENDS relance la configuration quand la liste des fichiers change.
file(GLOB_RECURSE EXAMENS_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)

add_library(uincampus_examens ${EXAMENS_SOURCES})

target_include_directories(uincampus_examens PUBLIC include)
target_compile_features(uincampus_examens PUBLIC cxx_std_23)
target_link_libraries(uincampus_examens PUBLIC uincampus_core PRIVATE uincampus_options)

# Application console
add_executable(uin-examens app/main.cpp)
target_link_libraries(uin-examens PRIVATE uincampus_examens uincampus_options)

# Programme de vérification
add_executable(uincampus_examens_verification tests/verification.cpp)
target_link_libraries(uincampus_examens_verification PRIVATE uincampus_examens uincampus_options)
add_test(NAME verification COMMAND uincampus_examens_verification)
