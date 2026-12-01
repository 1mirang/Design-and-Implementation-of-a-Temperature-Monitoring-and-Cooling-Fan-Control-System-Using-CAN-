/* =========================================================================
 * PHẦN 3: Can_GetControllerErrorState()
 * Tham chiếu AUTOSAR CP R4.4.0: [SWS_Can_91004] .. [SWS_Can_91008]
 * ========================================================================= */
Std_ReturnType Can_GetControllerErrorState(uint8_t ControllerId, Can_ErrorStateType* ErrorStatePtr) {
    if (Can_CurrentState == CAN_CS_UNINIT) {
#if CAN_DEV_ERROR_DETECT
        Det_ReportError(CAN_MODULE_ID, 0U, CAN_SID_GET_ERROR_STATE, CAN_E_UNINIT);
#endif
        return E_NOT_OK;
    }
    if (ControllerId != Can_ActiveCtrlId) {
#if CAN_DEV_ERROR_DETECT
        Det_ReportError(CAN_MODULE_ID, 0U, CAN_SID_GET_ERROR_STATE, CAN_E_PARAM_CONTROLLER);
#endif
        return E_NOT_OK;
    }
    if (ErrorStatePtr == NULL) {
#if CAN_DEV_ERROR_DETECT
        Det_ReportError(CAN_MODULE_ID, 0U, CAN_SID_GET_ERROR_STATE, CAN_E_PARAM_POINTER);
#endif
        return E_NOT_OK;
    }

    twai_status_info_t status_info;
    if (twai_get_status_info(&status_info) != ESP_OK) {
        return E_NOT_OK;
    }

    if (status_info.state == TWAI_STATE_BUS_OFF) {
        *ErrorStatePtr = CAN_ERRORSTATE_BUSOFF;
    } else if ((status_info.tx_error_counter >= 128U) || (status_info.rx_error_counter >= 128U)) {
        *ErrorStatePtr = CAN_ERRORSTATE_PASSIVE;
    } else {
        *ErrorStatePtr = CAN_ERRORSTATE_ACTIVE;
    }
    return E_OK;
}
