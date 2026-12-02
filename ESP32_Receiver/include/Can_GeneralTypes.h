/*
 * Can_GeneralTypes.h
 * AUTOSAR CP Release 4.4.0 [SWS_Can_00436] Shared Types for Can & CanIf
 */
#ifndef CAN_GENERAL_TYPES_H
#define CAN_GENERAL_TYPES_H

#include "StandardTypes.h"
#include "ComStackTypes.h"

/* [SWS_Can_00039] Extension to Std_ReturnType */
#define CAN_BUSY ((Std_ReturnType)0x02u)

/* [SWS_Can_00416] 2 MSB encode frame type: 00=STD CAN, 10=EXT CAN */
typedef uint32 Can_IdType;

/* [SWS_Can_00429] Hardware object handle */
typedef uint8  Can_HwHandleType;

/* [SWS_Can_00415] */
typedef struct {
    PduIdType  swPduHandle;
    uint8      length;
    Can_IdType id;
    uint8*     sdu;
} Can_PduType;

/* [SWS_CAN_00496] */
typedef struct {
    Can_IdType       CanId;
    Can_HwHandleType Hoh;
    uint8            ControllerId;
} Can_HwType;

/* [SWS_Can_91003] */
typedef enum {
    CAN_ERRORSTATE_ACTIVE = 0x00u,
    CAN_ERRORSTATE_PASSIVE,
    CAN_ERRORSTATE_BUSOFF
} Can_ErrorStateType;

/* [SWS_Can_91013] */
typedef enum {
    CAN_CS_UNINIT  = 0x00u,
    CAN_CS_STARTED = 0x01u,
    CAN_CS_STOPPED = 0x02u,
    CAN_CS_SLEEP   = 0x03u
} Can_ControllerStateType;

#endif /* CAN_GENERAL_TYPES_H */
