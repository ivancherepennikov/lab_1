/* Адаптация CROOTEnumConnections.h. Copyright (c) 2018 Vladimir Bashev. All rights reserved. */
#ifndef __C_PRNG_ENUM_CONNECTIONS_H__
#define __C_PRNG_ENUM_CONNECTIONS_H__
#include "IEcoEnumConnections.h"
#include "IdEcoList1.h"
#include "IEcoSystem1.h"
#include "IdEcoMemoryManager1.h"
typedef struct CPrngEnumConnections* CPrngEnumConnectionsPtr_t;
typedef struct CPrngEnumConnections {
    IEcoEnumConnectionsVTbl* m_pVTblIEC;
    uint32_t m_cRef, m_cIndex;
    IEcoMemoryAllocator1* m_pIMem;
    uint32_t count;
    EcoConnectionData* data;
} CPrngEnumConnections;

int16_t createCPrngEnumConnections(IEcoMemoryAllocator1* mem, IEcoList1* list, IEcoEnumConnections** out);
#endif
