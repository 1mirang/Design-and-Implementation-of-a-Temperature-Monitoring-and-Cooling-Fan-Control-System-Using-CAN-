/*
 * CanIf_Can.h
 * AUTOSAR CP Release 4.4.0 CanIf Callback Interfaces called by Can Driver
 */
#ifndef CANIF_CAN_H
#define CANIF_CAN_H

#include "Can_GeneralTypes.h"

void CanIf_TxConfirmation(PduIdType CanTxPduId);
void CanIf_RxIndication(const Can_HwType* Mailbox, const PduInfoType* PduInfoPtr);
void CanIf_ControllerBusOff(uint8 ControllerId);
void CanIf_ControllerModeIndication(uint8 ControllerId, Can_ControllerStateType ControllerMode);

#endif /* CANIF_CAN_H */
