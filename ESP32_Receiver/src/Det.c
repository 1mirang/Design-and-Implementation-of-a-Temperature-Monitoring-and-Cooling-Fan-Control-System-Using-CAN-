/*
 * Det.c
 * Default Error Tracer (Development & Runtime Errors)
 */
#include "Det.h"

uint16 Det_LastModuleId    = 0u;
uint8  Det_LastInstanceId  = 0u;
uint8  Det_LastApiId       = 0u;
uint8  Det_LastErrorId     = 0u;
uint32 Det_ErrorCount      = 0u;

uint16 Det_LastRtModuleId  = 0u;
uint8  Det_LastRtApiId     = 0u;
uint8  Det_LastRtErrorId   = 0u;
uint32 Det_RuntimeErrCount = 0u;

Std_ReturnType Det_ReportError(
    uint16 ModuleId,
    uint8  InstanceId,
    uint8  ApiId,
    uint8  ErrorId)
{
    Det_LastModuleId   = ModuleId;
    Det_LastInstanceId = InstanceId;
    Det_LastApiId      = ApiId;
    Det_LastErrorId    = ErrorId;
    Det_ErrorCount++;
    return E_OK;
}

Std_ReturnType Det_ReportRuntimeError(
    uint16 ModuleId,
    uint8  InstanceId,
    uint8  ApiId,
    uint8  ErrorId)
{
    (void)InstanceId;
    Det_LastRtModuleId = ModuleId;
    Det_LastRtApiId    = ApiId;
    Det_LastRtErrorId  = ErrorId;
    Det_RuntimeErrCount++;
    return E_OK;
}
