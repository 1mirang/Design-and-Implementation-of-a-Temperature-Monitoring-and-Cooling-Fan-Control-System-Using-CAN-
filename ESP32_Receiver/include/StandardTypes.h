/*
 * StandardTypes.h
 * AUTOSAR CP Release 4.4.0 Standard Types for ESP32
 */
#ifndef STANDARD_TYPES_H
#define STANDARD_TYPES_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define E_OK        ((Std_ReturnType)0x00u)
#define E_NOT_OK    ((Std_ReturnType)0x01u)

#define STD_LOW     (0x00u)
#define STD_HIGH    (0x01u)
#define STD_IDLE    (0x00u)
#define STD_ACTIVE  (0x01u)
#define STD_OFF     (0x00u)
#define STD_ON      (0x01u)

#ifndef TRUE
#define TRUE        (1u)
#endif

#ifndef FALSE
#define FALSE       (0u)
#endif

typedef uint8_t  uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef uint64_t uint64;
typedef uint8_t  boolean;
typedef uint8_t  Std_ReturnType;

typedef struct {
    uint16 vendorID;
    uint16 moduleID;
    uint8  sw_major_version;
    uint8  sw_minor_version;
    uint8  sw_patch_version;
} Std_VersionInfoType;

#endif /* STANDARD_TYPES_H */
