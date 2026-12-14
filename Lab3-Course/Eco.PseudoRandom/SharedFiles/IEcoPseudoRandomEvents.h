#ifndef IECO_PSEUDO_RANDOM_EVENTS_H
#define IECO_PSEUDO_RANDOM_EVENTS_H

#include "IEcoBase1.h"

/* 71F48C1D-18E4-47F9-91A8-0575B98F8B39 */
#ifndef __IID_IEcoPseudoRandomEvents
#define __IID_IEcoPseudoRandomEvents
static const UGUID IID_IEcoPseudoRandomEvents = {
    0x01, 0x10, {0x71, 0xF4, 0x8C, 0x1D, 0x18, 0xE4, 0x47, 0xF9,
                 0x91, 0xA8, 0x05, 0x75, 0xB9, 0x8F, 0x8B, 0x39}
};
#endif

typedef struct IEcoPseudoRandomEvents* IEcoPseudoRandomEventsPtr_t;
typedef struct IEcoPseudoRandomEventsVTbl {
    int16_t (ECOCALLMETHOD *QueryInterface)(IEcoPseudoRandomEventsPtr_t me,
                                          const UGUID* riid, voidptr_t* ppv);
    uint32_t (ECOCALLMETHOD *AddRef)(IEcoPseudoRandomEventsPtr_t me);
    uint32_t (ECOCALLMETHOD *Release)(IEcoPseudoRandomEventsPtr_t me);

    /* Synchronous notifications after a successful Init or Next. Source is
       borrowed for the call. bits is the requested width, taps is the resolved
       mask, and seed is the value stored in the register. */
    int16_t (ECOCALLMETHOD *OnInitialized)(IEcoPseudoRandomEventsPtr_t me,
                                       IEcoUnknown* source, uint16_t bits,
                                       uint64_t seed, uint64_t taps);

    /* feedback is the inserted bit for Fibonacci, or the outgoing bit
       that selects the mask XOR for Galois. */
    int16_t (ECOCALLMETHOD *OnStep)(IEcoPseudoRandomEventsPtr_t me,
                                IEcoUnknown* source, uint64_t before,
                                uint16_t feedback, uint64_t after);
} IEcoPseudoRandomEventsVTbl;

interface IEcoPseudoRandomEvents {
    IEcoPseudoRandomEventsVTbl* pVTbl;
} IEcoPseudoRandomEvents;

#endif
