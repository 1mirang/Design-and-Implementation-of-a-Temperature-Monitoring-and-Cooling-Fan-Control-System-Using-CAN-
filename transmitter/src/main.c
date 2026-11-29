
#include <stddef.h>
#include "sdk_project_config.h"
#include "pin_mux.h"
#include "Can.h"
#include "Can_GeneralTypes.h"
#include "CanIf.h"

/* =========================================================
 * TEST MONITOR
 * Xem cac bien nay trong S32 Design Studio Debugger
 * ========================================================= */

volatile uint8 TestStep = 0u;
volatile uint8 TestResult[20] = {0u};

volatile Std_ReturnType TestRet = E_NOT_OK;
Can_ControllerStateType TestMode;
Std_VersionInfoType TestVersion;

Can_ConfigType TestConfig;
Can_HwType TestHth[2];

/* =========================================================
 * MAIN - CAN DRIVER TEST
 * ========================================================= */

int main(void)
{
    /* -----------------------------------------------------
     * 0. Khoi tao Clock va Pin
     * ----------------------------------------------------- */

    TestStep = 1u;

    if (CLOCK_DRV_Init(&clockMan1_InitConfig0) != STATUS_SUCCESS)
    {
        TestStep = 100u;
        while (1) {}
    }

    if (PINS_DRV_Init(NUM_OF_CONFIGURED_PINS0,
                      g_pin_mux_InitConfigArr0) != STATUS_SUCCESS)
    {
        TestStep = 101u;
        while (1) {}
    }

    /* -----------------------------------------------------
     * 1. TEST Can_Init - cac truong hop loi
     * ----------------------------------------------------- */

    /* INIT_01: Config = NULL */
    TestStep = 2u;
    Can_Init(NULL);

    /* INIT_02: HwUnit khong hop le */
    TestStep = 3u;
    TestConfig = Can_ConfigSet;
    TestConfig.HwUnit = 1u;
    Can_Init(&TestConfig);

    /* INIT_03: MaxMsgBuff = 0 */
    TestStep = 4u;
    TestConfig = Can_ConfigSet;
    TestConfig.MaxMsgBuff = 0u;
    Can_Init(&TestConfig);

    /* INIT_04: MaxMsgBuff vuot gioi han */
    TestStep = 5u;
    TestConfig = Can_ConfigSet;
    TestConfig.MaxMsgBuff = 17u;
    Can_Init(&TestConfig);

    /* INIT_05: Hth = NULL */
    TestStep = 6u;
    TestConfig = Can_ConfigSet;
    TestConfig.Hth = NULL;
    Can_Init(&TestConfig);

    /* INIT_06: Hoh vuot MaxMsgBuff */
    TestStep = 7u;
    TestConfig = Can_ConfigSet;

    TestHth[0] = Can_ConfigSet.Hth[0];
    TestHth[1] = Can_ConfigSet.Hth[1];

    TestHth[0].Hoh = 16u;
    TestConfig.Hth = TestHth;

    Can_Init(&TestConfig);

    /* -----------------------------------------------------
     * 2. TEST Can_Init - cau hinh hop le
     * ----------------------------------------------------- */

    TestStep = 8u;
    Can_Init(&Can_ConfigSet);

    /* INIT_07: Goi Init lan thu hai */
    TestStep = 9u;
    Can_Init(&Can_ConfigSet);

    /* -----------------------------------------------------
     * 3. Khoi tao CanIf de test Controller Mode
     * ----------------------------------------------------- */

    TestStep = 10u;
    CanIf_Init(&CanIf_ConfigSet);

    /* -----------------------------------------------------
     * 4. TEST Can_GetControllerMode
     * ----------------------------------------------------- */

    /* GETMODE_01: Doc mode khi STOPPED */
    TestStep = 11u;
    TestRet = Can_GetControllerMode(0u, &TestMode);
    TestResult[0] = (TestRet == E_OK &&
                     TestMode == CAN_CS_STOPPED) ? 1u : 2u;

    /* GETMODE_02: Controller khong hop le */
    TestStep = 12u;
    TestRet = Can_GetControllerMode(1u, &TestMode);

    /* GETMODE_03: Pointer NULL */
    TestStep = 13u;
    TestRet = Can_GetControllerMode(0u, NULL);

    /* -----------------------------------------------------
     * 5. TEST Can_GetVersionInfo
     * ----------------------------------------------------- */

    /* VERSION_01: Pointer hop le */
    TestStep = 14u;
    Can_GetVersionInfo(&TestVersion);

    TestResult[1] =
        (TestVersion.moduleID == 80u &&
         TestVersion.sw_major_version == 1u &&
         TestVersion.sw_minor_version == 0u &&
         TestVersion.sw_patch_version == 0u) ? 1u : 2u;

    /* VERSION_02: Pointer NULL */
    TestStep = 15u;
    Can_GetVersionInfo(NULL);

    /* -----------------------------------------------------
     * 6. TEST Can_SetControllerMode
     * ----------------------------------------------------- */

    /* MODE_01: STOPPED -> STARTED */
    TestStep = 16u;
    TestRet = Can_SetControllerMode(0u, CAN_CS_STARTED);
    TestResult[2] = (TestRet == E_OK) ? 1u : 2u;

    /* GETMODE_04: Doc mode STARTED */
    TestStep = 17u;
    TestRet = Can_GetControllerMode(0u, &TestMode);
    TestResult[3] =
        (TestRet == E_OK && TestMode == CAN_CS_STARTED) ? 1u : 2u;

    /* MODE_02: STARTED -> STARTED (khong hop le) */
    TestStep = 18u;
    TestRet = Can_SetControllerMode(0u, CAN_CS_STARTED);

    /* DEINIT_01: DeInit khi STARTED */
    TestStep = 19u;
    Can_DeInit();

    /* MODE_03: STARTED -> STOPPED */
    TestStep = 20u;
    TestRet = Can_SetControllerMode(0u, CAN_CS_STOPPED);
    TestResult[4] = (TestRet == E_OK) ? 1u : 2u;

    /* MODE_04: STOPPED -> SLEEP */
    TestStep = 21u;
    TestRet = Can_SetControllerMode(0u, CAN_CS_SLEEP);
    TestResult[5] = (TestRet == E_OK) ? 1u : 2u;

    /* MODE_05: SLEEP -> STOPPED */
    TestStep = 22u;
    TestRet = Can_SetControllerMode(0u, CAN_CS_STOPPED);
    TestResult[6] = (TestRet == E_OK) ? 1u : 2u;

    /* MODE_06: Controller khong hop le */
    TestStep = 23u;
    TestRet = Can_SetControllerMode(1u, CAN_CS_STARTED);

    /* MODE_07: Transition khong hop le */
    TestStep = 24u;
    TestRet = Can_SetControllerMode(0u,
                                    (Can_ControllerStateType)99u);

    /* -----------------------------------------------------
     * 7. TEST Can_DeInit
     * ----------------------------------------------------- */

    /* DEINIT_02: DeInit khi STOPPED */
    TestStep = 25u;
    Can_DeInit();

    /* DEINIT_03: DeInit lan hai khi UNINIT */
    TestStep = 26u;
    Can_DeInit();

    /* -----------------------------------------------------
     * TEST HOAN TAT
     * ----------------------------------------------------- */

    TestStep = 99u;

    while (1)
    {
    }
}


