/*
 * Can.h
 * AUTOSAR CP Release 4.4.0 CAN Driver Header for ESP32 (TWAI)
 */
#ifndef CAN_H
#define CAN_H

#include "Can_GeneralTypes.h"
#include "driver/twai.h"

/* --- Module & Version Information --------------------------------------- */
#define CAN_VENDOR_ID                   (0x0000u)
#define CAN_MODULE_ID                   (80u)
#define CAN_SW_MAJOR_VERSION            (1u)
#define CAN_SW_MINOR_VERSION            (0u)
#define CAN_SW_PATCH_VERSION            (0u)

/* --- Pre-compile Configuration ------------------------------------------ */
#define CAN_DEV_ERROR_DETECT            STD_ON
#define CAN_VERSION_INFO_API            STD_ON
#define CAN_CONTROLLER_CNT              (1u)
#define CAN_MODE_POLL_MAX_ITER          (1000u)

/* --- Service IDs (AUTOSAR SWS_CANDriver CP R4.4.0 Chapter 8) ------------ */
#define CAN_SID_INIT                    (0x00u) /* [SWS_Can_00223] */
#define CAN_SID_MAIN_FUNCTION_WRITE     (0x01u) /* [SWS_Can_00225] */
#define CAN_SID_SET_CONTROLLER_MODE     (0x03u) /* [SWS_Can_00230] */
#define CAN_SID_WRITE                   (0x06u) /* [SWS_Can_00233] */
#define CAN_SID_GET_VERSION_INFO        (0x07u) /* [SWS_Can_00224] */
#define CAN_SID_MAIN_FUNCTION_READ      (0x08u) /* [SWS_Can_00226] */
#define CAN_SID_MAIN_FUNCTION_BUSOFF    (0x09u) /* [SWS_Can_00227] */
#define CAN_SID_MAIN_FUNCTION_WAKEUP    (0x0Au) /* [SWS_Can_00228] */
#define CAN_SID_MAIN_FUNCTION_MODE      (0x0Cu) /* [SWS_Can_00368] */
#define CAN_SID_DEINIT                  (0x10u) /* [SWS_Can_91002] */
#define CAN_SID_GET_ERROR_STATE         (0x11u) /* [SWS_Can_91004] */
#define CAN_SID_GET_CONTROLLER_MODE     (0x12u) /* [SWS_Can_91014] */
#define CAN_SID_GET_RX_ERR_COUNTER      (0x30u) /* [SWS_Can_00511] */
#define CAN_SID_GET_TX_ERR_COUNTER      (0x31u) /* [SWS_Can_00516] */

/* --- Development Errors (AUTOSAR SWS_CANDriver 7.11.1) ------------------ */
#define CAN_E_PARAM_POINTER             (0x01u)
#define CAN_E_PARAM_HANDLE              (0x02u)
#define CAN_E_PARAM_DATA_LENGTH         (0x03u)
#define CAN_E_PARAM_CONTROLLER          (0x04u)
#define CAN_E_UNINIT                    (0x05u)
#define CAN_E_TRANSITION                (0x06u)
#define CAN_E_PARAM_BAUDRATE            (0x07u)
#define CAN_E_ICOM_CONFIG_INVALID       (0x08u)
#define CAN_E_INIT_FAILED               (0x09u)

/* --- Runtime Errors (AUTOSAR SWS_CANDriver 7.11.2) ---------------------- */
#define CAN_E_DATALOST                  (0x01u)

/* --- [SWS_Can_00413] Post-Build / Init Configuration Type for ESP32 TWAI */
typedef struct {
    uint8                ControllerId;  /* CanControllerId (0)             */
    int                  TxPin;         /* ESP32 GPIO TX (CTX -> GPIO 21)  */
    int                  RxPin;         /* ESP32 GPIO RX (CRX -> GPIO 22)  */
    twai_mode_t          OperatingMode; /* TWAI_MODE_NORMAL / NO_ACK       */
    uint32               BaudrateKbps;  /* Nominal bitrate (500 kbps)      */
    twai_timing_config_t TimingConfig;  /* TWAI bit timing configuration   */
    twai_filter_config_t FilterConfig;  /* TWAI hardware acceptance filter */
    uint32               TxQueueLen;    /* TWAI TX queue length            */
    uint32               RxQueueLen;    /* TWAI RX queue length            */
} Can_ConfigType;

extern const Can_ConfigType Can_ConfigSet;

/* --- Shared Driver State (defined in Can.c, used by Rx/BusOff modules) -- */
extern Can_ControllerStateType Can_CurrentState;
extern uint8                   Can_ActiveCtrlId;
extern bool                    Can_ModePending;
extern uint32                  Can_LastRxMissed;

/* --- AUTOSAR CAN Driver APIs -------------------------------------------- */
void Can_Init(const Can_ConfigType* Config);
void Can_GetVersionInfo(Std_VersionInfoType* versioninfo);
void Can_DeInit(void);
Std_ReturnType Can_SetControllerMode(uint8 Controller, Can_ControllerStateType Transition);
Std_ReturnType Can_GetControllerMode(uint8 Controller, Can_ControllerStateType* ControllerModePtr);
Std_ReturnType Can_GetControllerErrorState(uint8 ControllerId, Can_ErrorStateType* ErrorStatePtr);
Std_ReturnType Can_GetControllerRxErrorCounter(uint8 ControllerId, uint8* RxErrorCounterPtr);
Std_ReturnType Can_GetControllerTxErrorCounter(uint8 ControllerId, uint8* TxErrorCounterPtr);
Std_ReturnType Can_Write(Can_HwHandleType Hth, const Can_PduType* PduInfo);

#endif /* CAN_H */
