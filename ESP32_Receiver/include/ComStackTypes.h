/*
 * ComStackTypes.h
 * AUTOSAR CP Release 4.4.0 Communication Stack Types for ESP32
 */
#ifndef COMSTACK_TYPES_H
#define COMSTACK_TYPES_H

#include "StandardTypes.h"

typedef uint16 PduIdType;
typedef uint8  PduLengthType;

typedef struct {
    uint8*        SduDataPtr;
    uint8*        MetaDataPtr;
    PduLengthType SduLength;
} PduInfoType;

#endif /* COMSTACK_TYPES_H */
