/* =========================================================================
 * PHẦN 1: Can_MainFunction_Read()
 * Tham chiếu AUTOSAR CP R4.4.0:
 * [SWS_Can_00226], [SWS_Can_00108], [SWS_Can_00279],
 * [SWS_Can_00423], [SWS_Can_00395], [SWS_Can_00236]
 * ========================================================================= */
void Can_MainFunction_Read(void) {
    if (Can_CurrentState != CAN_CS_STARTED) {
        return;
    }

    /* [SWS_Can_00395]: Kiểm tra tràn/mất gói trong RX FIFO */
    twai_status_info_t status_info;
    if (twai_get_status_info(&status_info) == ESP_OK) {
        if (status_info.rx_missed_count > Can_LastRxMissed) {
            Can_LastRxMissed = status_info.rx_missed_count;
            Det_ReportRuntimeError(CAN_MODULE_ID, 0U, CAN_SID_MAIN_FUNCTION_READ, CAN_E_DATALOST);
        }
    }

    twai_message_t rx_msg;
    while (twai_receive(&rx_msg, 0) == ESP_OK) {
        /* [SWS_Can_00236]: Bỏ qua Remote Transmission Request (RTR) */
        if (rx_msg.rtr != 0U) {
            continue;
        }

        Can_HwType  mailbox;
        PduInfoType pdu_info;

        /* [SWS_Can_00423]: Gán bit 31 = 1 nếu là Extended CAN ID */
        mailbox.CanId        = (rx_msg.extd != 0U) ? (rx_msg.identifier | 0x80000000UL) : rx_msg.identifier;
        mailbox.Hoh          = 0U;
        mailbox.ControllerId = Can_ActiveCtrlId;

        pdu_info.SduDataPtr  = rx_msg.data;
        pdu_info.MetaDataPtr = NULL;
        pdu_info.SduLength   = rx_msg.data_length_code;

        /* [SWS_Can_00279]: Chuyển PDU lên tầng CanIf */
        CanIf_RxIndication(&mailbox, &pdu_info);
    }
}
