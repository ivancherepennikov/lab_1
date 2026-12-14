/* Адаптация CROOTSink.h. Copyright (c) 2016 Vladimir Bashev. All rights reserved. */
#ifndef __C_PRNG_SINK_H__
#define __C_PRNG_SINK_H__
#include "IEcoPseudoRandomEvents.h"

typedef struct CPrngSink {
    IEcoPseudoRandomEventsVTbl* m_pVTblIPrngEvents;
    uint32_t m_cRef;
    const char* name;
    unsigned init[2], steps[2];
    int valid;
} CPrngSink;

extern IEcoPseudoRandomEventsVTbl sinkTable;
extern IEcoUnknown* sources[2];
extern const char* names[2];
extern const uint32_t masks[2], states[2][3];
#endif
