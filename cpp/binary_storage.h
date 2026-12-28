#ifndef BINARY_STORAGE_H
#define BINARY_STORAGE_H
#include "registry.h"

bool saveBinary(const char* filename, Registry& r);
bool loadBinary(const char* filename, Registry& r);
#endif
