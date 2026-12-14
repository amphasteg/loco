target_sources(loco 
  PRIVATE
    init.c
    print.c
)

target_sources(loco
  PRIVATE
  FILE_SET private_headers
  TYPE HEADERS
  FILES
    operations.h
    bignum.h
)
