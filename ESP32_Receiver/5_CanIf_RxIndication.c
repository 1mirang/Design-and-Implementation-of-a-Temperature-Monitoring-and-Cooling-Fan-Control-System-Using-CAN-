/* =========================================================================
 * Tham chiếu AUTOSAR CP R4.4.0:
 * [SWS_CANIF_00006], [SWS_CANIF_00421], [SWS_CANIF_00419], [SWS_CANIF_00416],
 * [SWS_CANIF_00877], [SWS_CANIF_00389], [SWS_CANIF_00390], [SWS_CANIF_00026],
 * [SWS_CANIF_00168], [SWS_CANIF_00135]
 * ========================================================================= */
void CanIf_RxIndication(const Can_HwType* Mailbox, const PduInfoType* PduInfoPtr) {
    if ((CanIf_CtrlMode == CAN_CS_UNINIT) || (CanIf_ActiveCfg == NULL)) {
        return;
    }
    if ((Mailbox == NULL) || (PduInfoPtr == NULL) || (PduInfoPtr->SduDataPtr == NULL)) {
#if CANIF_DEV_ERROR_DETECT
        Det_ReportError(CANIF_MODULE_ID, 0U, CANIF_SID_RX_INDICATION, CANIF_E_PARAM_POINTER);
#endif
        return;
    }
    if (Mailbox->Hoh != 0U) {
#if CANIF_DEV_ERROR_DETECT
        Det_ReportError(CANIF_MODULE_ID, 0U, CANIF_SID_RX_INDICATION, CANIF_E_PARAM_HOH);
#endif
        return;
    }

    uint32_t rx_id_raw  = Mailbox->CanId & 0x1FFFFFFFUL;
    uint32_t rx_id_type = Mailbox->CanId & 0xC0000000UL;

    /* [SWS_CANIF_00389]: Lọc phần mềm theo danh sách RxPduCfg */
    for (uint8_t i = 0U; i < CanIf_ActiveCfg->NumRxPdus; i++) {
        const CanIf_RxPduCfgType* cfg = &CanIf_ActiveCfg->RxPduCfg[i];
        uint32_t cfg_id_raw  = cfg->CanId & 0x1FFFFFFFUL;
        uint32_t cfg_id_type = cfg->CanId & 0xC0000000UL;

        if ((cfg->Hoh == Mailbox->Hoh) && (cfg_id_raw == rx_id_raw) && (cfg_id_type == rx_id_type)) {
            /* [SWS_CANIF_00390], [SWS_CANIF_00168]: Kiểm tra độ dài dữ liệu DLC */
            if (cfg->LengthCheck && (PduInfoPtr->SduLength < cfg->DataLength)) {
                Det_ReportRuntimeError(CANIF_MODULE_ID, 0U, CANIF_SID_RX_INDICATION, CANIF_E_INVALID_DATA_LENGTH);
                return;
            }
            /* [SWS_CANIF_00135]: Gửi dữ liệu hợp lệ lên tầng ứng dụng */
            User_CanRxIndication(cfg->RxPduId, PduInfoPtr);
            return;
        }
    }
}
