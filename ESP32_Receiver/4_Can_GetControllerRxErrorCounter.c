/* =========================================================================
 
 * Tham chiếu AUTOSAR CP R4.4.0: [SWS_Can_00511] .. [SWS_Can_00515]
 * ========================================================================= */
Std_ReturnType Can_GetControllerRxErrorCounter(uint8_t ControllerId, uint8_t* RxErrorCounterPtr) {
    if (Can_CurrentState == CAN_CS_UNINIT) {
#if CAN_DEV_ERROR_DETECT
        Det_ReportError(CAN_MODULE_ID, 0U, CAN_SID_GET_RX_ERR_COUNTER, CAN_E_UNINIT);
#endif
        return E_NOT_OK;
    }
    if (ControllerId != Can_ActiveCtrlId) {
#if CAN_DEV_ERROR_DETECT
        Det_ReportError(CAN_MODULE_ID, 0U, CAN_SID_GET_RX_ERR_COUNTER, CAN_E_PARAM_CONTROLLER);
#endif
        return E_NOT_OK;
    }
    if (RxErrorCounterPtr == NULL) {
#if CAN_DEV_ERROR_DETECT
        Det_ReportError(CAN_MODULE_ID, 0U, CAN_SID_GET_RX_ERR_COUNTER, CAN_E_PARAM_POINTER);
#endif
        return E_NOT_OK;
    }

    twai_status_info_t status_info;
    if (twai_get_status_info(&status_info) != ESP_OK) {
        return E_NOT_OK;
    }

    *RxErrorCounterPtr = (uint8_t)(status_info.rx_error_counter & 0xFFU);
    return E_OK;
}
