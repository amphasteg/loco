#ifndef LOCO_WSA
#define LOCO_WSA
#include <loco_response_codes.h>

/** If on a Windows-based platform, this function will intialize WSA for usage,
 * otherwise, return success.
 **/
enum response_code initialize_wsa();
void wsa_cleanup();

#endif
