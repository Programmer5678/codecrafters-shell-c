add_library(Criterion::Criterion UNKNOWN IMPORTED)
find_library(CRITERION_LIBRARY NAMES criterion)
#alternative to find_library is directly setting it set( CRITERION_LIBRARY /usr/lib/x86_64-linux-gnu/libcriterion.so )

set_target_properties(Criterion::Criterion PROPERTIES
        IMPORTED_LOCATION "${CRITERION_LIBRARY}"
#        redundant in our case because /usr/include is searched anyways
#        INTERFACE_INCLUDE_DIRECTORIES "${CRITERION_INCLUDE_DIR}"
)