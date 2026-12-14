#ifndef PRNG_EVENTS_H
#define PRNG_EVENTS_H

#include "CPrngConnectionPoint.h"
#include "IEcoEnumConnections.h"

typedef struct PrngEvents {
    IEcoConnectionPointContainer container;
    CPrngConnectionPoint point;
    IEcoUnknown* owner;
} PrngEvents;

void PrngEventsInit(PrngEvents*, IEcoUnknown*, IEcoMemoryAllocator1*, IEcoSystem1*);
int16_t PrngEventsPrepare(PrngEvents*, IEcoEnumConnections**);
void PrngEventsFire(PrngEvents*, IEcoEnumConnections*, int initialized, uint64_t first, uint64_t second, uint16_t detail);
#endif
