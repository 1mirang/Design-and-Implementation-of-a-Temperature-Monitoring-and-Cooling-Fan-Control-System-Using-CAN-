/*
 * Det.h
 * AUTOSAR CP Release 4.4.0 Default Error Tracer Interface
 */
#ifndef DET_H
#define DET_H

#include "StandardTypes.h"

Std_ReturnType Det_ReportError(
    uint16 ModuleId,
    uint8  InstanceId,
    uint8  ApiId,
    uint8  ErrorId
);

Std_ReturnType Det_ReportRuntimeError(
    uint16 ModuleId,
    uint8  InstanceId,
    uint8  ApiId,
    uint8  ErrorId
);

#endif /* DET_H */
