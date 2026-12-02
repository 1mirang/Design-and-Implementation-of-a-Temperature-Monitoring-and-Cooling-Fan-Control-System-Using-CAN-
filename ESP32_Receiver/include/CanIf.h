/*
 * CanIf.h
 * AUTOSAR CP Release 4.4.0 CAN Interface Header for ESP32
 */
#ifndef CANIF_H
#define CANIF_H

#include "CanIf_Can.h"

/* --- Module & Pre-compile Configuration --------------------------------- */
#define CANIF_MODULE_ID                         (60u)
#define CANIF_DEV_ERROR_DETECT                  STD_ON
#define CANIF_CONTROLLER_CNT                    (1u)
#define CANIF_TX_PDU_CNT                        (2u)
#define CANIF_RX_PDU_CNT                        (2u)

/* --- Service IDs (AUTOSAR SWS_CANInterface CP R4.4.0 Chapter 8) --------- */
#define CANIF_SID_INIT                          (0x01u) /* [SWS_CANIF_00001] */
#define CANIF_SID_DEINIT                        (0x02u) /* [SWS_CANIF_91002] */
#define CANIF_SID_SET_CONTROLLER_MODE           (0x03u) /* [SWS_CANIF_00003] */
#define CANIF_SID_GET_CONTROLLER_MODE           (0x04u) /* [SWS_CANIF_00229] */
#define CANIF_SID_TRANSMIT                      (0x49u) /* [SWS_CANIF_00005] */
#define CANIF_SID_TX_CONFIRMATION               (0x13u) /* [SWS_CANIF_00007] */
#define CANIF_SID_RX_INDICATION                 (0x14u) /* [SWS_CANIF_00006] */
#define CANIF_SID_CONTROLLER_BUSOFF             (0x16u) /* [SWS_CANIF_00218] */
#define CANIF_SID_CONTROLLER_MODE_INDICATION    (0x17u) /* [SWS_CANIF_00699] */

/* --- Development Errors (AUTOSAR SWS_CANInterface 7.27.1) --------------- */
#define CANIF_E_PARAM_CANID                     (10u)
#define CANIF_E_PARAM_HOH                       (12u)
#define CANIF_E_PARAM_LPDU                      (13u)
#define CANIF_E_PARAM_CONTROLLERID              (15u)
#define CANIF_E_PARAM_WAKEUPSOURCE              (16u)
#define CANIF_E_PARAM_TRCV                      (17u)
#define CANIF_E_PARAM_TRCVMODE                  (18u)
#define CANIF_E_PARAM_TRCVWAKEUPMODE            (19u)
#define CANIF_E_PARAM_POINTER                   (20u)
#define CANIF_E_PARAM_CTRLMODE                  (21u)
#define CANIF_E_PARAM_PDU_MODE                  (22u)
#define CANIF_E_UNINIT                          (30u)
#define CANIF_E_INVALID_TXPDUID                 (50u)
#define CANIF_E_INVALID_RXPDUID                 (60u)
#define CANIF_E_INIT_FAILED                     (80u)

/* --- Runtime Errors (AUTOSAR SWS_CANInterface 7.27.2) ------------------- */
#define CANIF_E_INVALID_DATA_LENGTH             (61u)
#define CANIF_E_DATA_LENGTH_MISMATCH            (62u)
#define CANIF_E_STOPPED                         (70u)
#define CANIF_E_TXPDU_LENGTH_EXCEEDED           (90u)

/* --- [SWS_CANIF_00137] CanIf_PduModeType -------------------------------- */
typedef enum {
    CANIF_OFFLINE           = 0x00u,
    CANIF_TX_OFFLINE        = 0x01u,
    CANIF_TX_OFFLINE_ACTIVE = 0x02u,
    CANIF_ONLINE            = 0x03u
} CanIf_PduModeType;

/* --- Rx L-PDU Configuration Item (compatible with ESP32_Receiver) ------- */
typedef struct {
    Can_HwHandleType Hoh;
    Can_IdType       CanId;       /* Bit 31 = 1 for Extended ID [SWS_Can_00416] */
    boolean          LengthCheck;
    PduLengthType    DataLength;
    PduIdType        RxPduId;
} CanIf_RxPduCfgType;

/* --- [SWS_CANIF_00144] CanIf_ConfigType --------------------------------- */
typedef struct {
    CanIf_PduModeType         DefaultPduMode;
    uint8                     ControllerCnt;
    uint8                     NumRxPdus;
    const CanIf_RxPduCfgType* RxPduCfg;
} CanIf_ConfigType;

extern const CanIf_ConfigType CanIf_ConfigSet;

/* --- Shared State (defined in CanIf.c, used by CanIf_RxIndication.c) ---- */
extern Can_ControllerStateType CanIf_CtrlMode;
extern const CanIf_ConfigType* CanIf_ActiveCfg;

/* --- AUTOSAR CanIf APIs ------------------------------------------------- */
void CanIf_Init(const CanIf_ConfigType* ConfigPtr);
Std_ReturnType CanIf_GetControllerMode(uint8 ControllerId, Can_ControllerStateType* ControllerModePtr);
Std_ReturnType CanIf_GetPduMode(uint8 ControllerId, CanIf_PduModeType* PduModePtr);

/* --- Upper-Layer Callback called by CanIf_RxIndication ------------------ */
void User_CanRxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr);

#endif /* CANIF_H */
