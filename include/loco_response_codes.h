#ifndef LOCO_RESPONSE_CODES
#define LOCO_RESPONSE_CODES

/// Response code of a given action. Similar to those defined by errno.
typedef enum {
  LOCO_SUCCESS = 0, ///< Indicates the successful execution of a function.
  ALLOC_ERROR,      ///< Indiciates a memory allocation error.
  WSA_UNAVAILABLE,  ///< Indicates there was an error caused by WSA being
                    ///< unavailable.
  WSA_ERROR,        ///< Indicates a miscellaneous error return by WSA.
  PROVIDED_NULL, ///< Indicates the user provided a null value to the function.
  ENUM_OUT_OF_RANGE, ///< Indicates the user provided a enum out of acceptable
                     ///< range.
  LOCO_FAIL = -1,    ///< Indicates a miscellaneous, nondescript error.
} response_code;

#endif
