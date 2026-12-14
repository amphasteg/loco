#include <error.h>
#include <error_set.h>
#include <loco_string.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct error_info {
  string *desc;
  response_code error_code;
} err_info = {NULL, LOCO_SUCCESS};

int error_and_print_message(const char *error_msg,
                            response_code response_code) {
  fprintf(stderr, "%s\n", error_msg);

  return response_code;
}

response_code init_err_info_desc(void) {
  if (err_info.desc != NULL)
    return LOCO_SUCCESS;

  err_info.desc = malloc(sizeof(string));

  if (err_info.desc == NULL) {
    free(err_info.desc);
    return ALLOC_ERROR;
  }

  err_info.desc->string = NULL;
  err_info.desc->string_size = 0;

  return LOCO_SUCCESS;
}

response_code alloc_error_desc_string(const unsigned len) {
  // Length + 1 to include null terminator
  const unsigned size = len + 1;
  char *new_string;

  if (err_info.desc->string == NULL)
    new_string = malloc(sizeof(char) * size);
  else
    new_string = realloc(err_info.desc->string, sizeof(char) * size);

  if (new_string == NULL) {
    free(err_info.desc->string);
    err_info.desc->string_size = 0;
    return ALLOC_ERROR;
  }

  err_info.desc->string_size = size;
  err_info.desc->string = new_string;
  err_info.desc->string[len] = '\0';

  return LOCO_SUCCESS;
}

void set_error_desc(const char *desc, const unsigned len,
                    response_code error_code) {
  if (init_err_info_desc() != LOCO_SUCCESS)
    return;

  err_info.error_code = error_code;

  if (alloc_error_desc_string(len) != LOCO_SUCCESS)
    return;

  strncpy(err_info.desc->string, desc, len);
}

const string *error_message_from_code(response_code code) {
  switch (code) {
  LOCO_SUCCESS:
    return ALLOC_STR("The process or function return successfully.");
  ALLOC_ERROR:
    return ALLOC_STR(
        "There was an issue assigning neccessary memory for "
        "the function to continue.");
  WSA_UNAVAILABLE:
    return ALLOC_STR("WSA was not available for startup. For more "
                     "information, retrieve the error from WSA.");
  WSA_ERROR:
    return ALLOC_STR("There was an issues starting WSA. For more "
                     "information. retrieve the error from WSA.");
  PROVIDED_NULL:
    return ALLOC_STR("A null value was provided. The function could "
                     "not continue further.");
  ENUM_OUT_OF_RANGE:
    return ALLOC_STR(
        "Enum provided a value that is out of acceptable range.");
  default:
    return ALLOC_STR(
        "An error occurred. No further information is available.");
  };
}

const string *get_error_desc(void) {
  if (err_info.desc != NULL || err_info.desc->string != NULL)
    return error_message_from_code(err_info.error_code);
}
