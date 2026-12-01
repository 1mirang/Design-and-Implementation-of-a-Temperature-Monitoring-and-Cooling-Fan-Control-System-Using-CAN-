/* =========================================================================

 * [SWS_Can_00227], [SWS_Can_00109], [SWS_Can_00020],
 * [SWS_Can_00272], [SWS_Can_00274]
 * ========================================================================= */
void Can_MainFunction_BusOff(void) {
    if (Can_CurrentState == CAN_CS_UNINIT) {
        return;
    }

    twai_status_info_t status_info;
    if (twai_get_status_info(&status_info) == ESP_OK) {
        if (status_info.state == TWAI_STATE_BUS_OFF) {
            if (Can_CurrentState != CAN_CS_STOPPED) {
                /* [SWS_Can_00272]: Chuyển sang STOPPED và báo lên CanIf */
                Can_CurrentState = CAN_CS_STOPPED;
                Can_ModePending  = false;
                CanIf_ControllerBusOff(Can_ActiveCtrlId);
            }
        }
    }
}
